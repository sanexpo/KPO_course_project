@echo off
setlocal
for /f "tokens=2 delims=:" %%C in ('chcp') do for /f %%P in ("%%C") do set "originalCodePage=%%P"
pushd "%~dp0Debug" || (
    pause
    exit /b 1
)

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" || (
    popd
    pause
    exit /b 1
)

:run
if exist "out.asm" del /q "out.asm"
if exist "out.asm" goto :buildError
.\PAS-2026.exe -in:in.txt -log:log.txt -out:out.txt || goto :buildError
if not exist "out.asm" goto :buildError

ml /c /coff /Foout.obj out.asm || goto :buildError
link /NOLOGO /SUBSYSTEM:CONSOLE /MACHINE:X86 /OUT:out.exe out.obj Library.lib kernel32.lib user32.lib || goto :buildError
.\out.exe
set "exitCode=%errorlevel%"
goto :finish

:buildError
echo Build failed. Check the console output and log.txt.
set "exitCode=1"

:finish
echo(
chcp 1251 >nul
choice /c RQ /n /m "[R] Запустить снова  [Q] Выйти: "
if "%errorlevel%"=="1" goto :run
popd
if defined originalCodePage chcp %originalCodePage% >nul
exit /b %exitCode%
