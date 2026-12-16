@echo off
setlocal EnableExtensions DisableDelayedExpansion
for /f "tokens=2 delims=:" %%C in ('chcp') do for /f %%P in ("%%C") do set "cp=%%P"
chcp 1251 >nul
set "root=%~dp0"
set "exe=%root%..\PAS-2026\Debug\PAS-2026.exe"
set "fail=1"
if not exist "%exe%" (
  echo Собери PAS-2026 в Debug.
  goto :end
)
set "results=%root%results\run-%random%-%random%"
mkdir "%results%" || goto :end
set "pass=0"
set "fail=0"
set "syn=.............. ...... ........ ... ......[.]"
set "sem=............. ...... ........ ... ......[.]"
set "lexerr=...... 1[0-9][0-9]:"
set "semerr=...... 3[0-9][0-9]:"

call :stage lexer Лексика
set /p "key=Enter — синтаксис: "
call :stage syntax Синтаксис
set /p "key=Enter — семантика: "
call :stage semantic Семантика
echo Прошли: %pass%. Не прошли: %fail%.
echo Журналы: "%results%"
goto :end

:stage
set "stage=%~1"
echo(
echo ===== %~2 =====
if not exist "%root%%stage%\cases.txt" (
  echo Нет cases.txt.
  set /a fail+=1 >nul
  exit /b
)
for /f "usebackq tokens=1-3* delims=|" %%A in ("%root%%stage%\cases.txt") do call :test "%%A" "%%B" "%%D"
exit /b

:test
set "dir=%results%\%stage%\%~n1"
set "expected=ошибка %~2"
if "%~2"=="6xx" set "expected=ошибка синтаксиса"
if "%~2"=="0" set "expected=без ошибок"
mkdir "%dir%" || goto :failed
pushd "%dir%" || goto :failed
"%exe%" -in:"%root%%stage%\%~1" -log:log.txt -out:out.txt <nul >console.txt 2>&1
if not "%errorlevel%"=="0" (
  set "ok=1"
) else (
  call :check "%~2" "%~3"
  if errorlevel 1 (set "ok=1") else set "ok=0"
)
popd
if "%ok%"=="1" goto :failed
set /a pass+=1 >nul
echo [ПРОЙДЕН] %~1 — %expected%
exit /b

:failed
set /a fail+=1 >nul
echo [НЕ ПРОЙДЕН] %~1 — ожидалось: %expected%
if exist "%dir%\console.txt" type "%dir%\console.txt"
echo Журнал: "%dir%\log.txt"
exit /b

:check
if not exist log.txt exit /b 1
if "%stage%"=="lexer" goto :lexer
findstr /r /b /c:"%lexerr%" log.txt >nul && exit /b 1
findstr /r /x /c:"%syn%" console.txt >nul
set "parsed=%errorlevel%"
if "%stage%"=="syntax" goto :syntax
if not "%parsed%"=="0" exit /b 1
findstr /r /x /c:"%sem%" console.txt >nul
if "%~1"=="0" (
  if errorlevel 1 exit /b 1
  findstr /r /b /c:"%semerr%" log.txt >nul && exit /b 1
  exit /b 0
)
if not errorlevel 1 exit /b 1
findstr /r /b /c:"...... %~1:" log.txt >nul || exit /b 1
findstr /r /b /c:"%semerr%" log.txt | findstr /v /r /b /c:"...... %~1:" >nul && exit /b 1
exit /b 0

:syntax
if "%~1"=="0" exit /b %parsed%
if "%parsed%"=="0" exit /b 1
set "code=%~1"
if "%code%"=="6xx" set "code=6[0-9][0-9]"
for /f "delims=:" %%C in ('findstr /r /b /c:"%code%:" log.txt') do (
  set "expected=ошибка %%C"
  exit /b 0
)
exit /b 1

:lexer
if not "%~1"=="0" (
  findstr /r /b /c:"...... %~1:" log.txt >nul && exit /b 0
  exit /b 1
)
findstr /r /b /c:"%lexerr%" log.txt >nul && exit /b 1
findstr /r /b /c:"---- .* ------$" log.txt >nul || exit /b 1
if not "%~2"=="" (
  findstr /l /c:"%~2" log.txt >nul || exit /b 1
)
exit /b 0

:end
pause
if defined cp chcp %cp% >nul
if "%fail%"=="0" exit /b 0
exit /b 1
