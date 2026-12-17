#include <stdexcept>
#include <filesystem>
#include <iostream>


#include "CArgs.h"

using namespace std;
namespace fs = std::filesystem;

//*************************************************************************************************
CArgs *CArgs::ms_pArgs = NULL;

//*************************************************************************************************
CArgs::CArgs (
    void)

{

}

//*************************************************************************************************
CArgs::~CArgs (
    void)

{

}

//*************************************************************************************************
CArgs* CArgs::getSingelton (
    void)

{
    if (!ms_pArgs)
    {
        ms_pArgs = new CArgs;
    }

    return (ms_pArgs);
}

//*************************************************************************************************
void CArgs::setArgs (
    int argc_p,
    char* argv_p[])

{
    if (argc_p < 2)
    {
        throw invalid_argument (string ("Input file missing"));
    }

    m_strInFile = string (argv_p[1]);
    
    fs::path pathIn_l (m_strInFile);

    if (!pathIn_l.extension ().compare ("json"))
    {
        throw invalid_argument (string ("Input file must be of type *.geojson"));
    }

    fs::path pathOut_l = pathIn_l.replace_extension (string (".poly"));
    m_strOutFile = pathOut_l.string ();
}

//*************************************************************************************************
