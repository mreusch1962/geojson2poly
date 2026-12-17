#pragma once

#include <string>

class CArgs
{
protected:
    CArgs (void);
    ~CArgs (void);

public:
    static CArgs *getSingelton (void);

public:
    void setArgs (int argc_p, char *argv_p[]);

public:
    std::string m_strInFile;
    std::string m_strOutFile;

protected:
    static CArgs *ms_pArgs;
};