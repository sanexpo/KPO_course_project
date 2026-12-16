#include "stdafx.h"
#include "Parm.h"
#include "Error.h"

namespace Parm
{
    PARM getparm(int argc, _TCHAR* argv[])
    {
        PARM parm;
        parm.in[0] = L'\0';
        parm.out[0] = L'\0';
        parm.log[0] = L'\0';

        for (int i = 1; i < argc; i++)
        {
            wchar_t* arg = argv[i];

            if (wcslen(arg) > PARM_MAX_SIZE)
                throw ERROR_THROW(104);

            if (wcsstr(arg, PARM_IN) == arg)
                wcscpy_s(parm.in, PARM_MAX_SIZE, arg + wcslen(PARM_IN));
            else if (wcsstr(arg, PARM_OUT) == arg)
                wcscpy_s(parm.out, PARM_MAX_SIZE, arg + wcslen(PARM_OUT));
            else if (wcsstr(arg, PARM_LOG) == arg)
                wcscpy_s(parm.log, PARM_MAX_SIZE, arg + wcslen(PARM_LOG));
        }
        if (wcslen(parm.in) == 0)
            throw ERROR_THROW(100);
        if (wcslen(parm.out) == 0)
        {
            wcscpy_s(parm.out, PARM_MAX_SIZE, parm.in);
            wcsncat_s(parm.out, PARM_MAX_SIZE, PARM_OUT_DEFAULT_EXT, wcslen(PARM_OUT_DEFAULT_EXT));
        }
        if (wcslen(parm.log) == 0)
        {
            wcscpy_s(parm.log, PARM_MAX_SIZE, parm.in);
            wcsncat_s(parm.log, PARM_MAX_SIZE, PARM_LOG_DEFAULT_EXT, wcslen(PARM_LOG_DEFAULT_EXT));
        }

        return parm;
    }
};