
#include <string>
#include <stdexcept>
#include <fstream>
#include <iostream>

#include <json/json.h>
#include <fmt/core.h>

#include "CWork.h"
#include "CArgs.h"

using namespace std;
using namespace Json;

//*************************************************************************************************
CWork::CWork (
    void)

{

}   

//*************************************************************************************************
CWork::~CWork (
    void)

{

}   

//*************************************************************************************************
void CWork::doWork (
    void)

{

    CArgs *pArgs_l = CArgs::getSingelton ();

    Json::Value root;
    Json::Reader reader;

    std::ifstream in(pArgs_l->m_strInFile);

    if (!in)
    {
        std::string errReason = fmt::format ("Cannot open file: {}", pArgs_l->m_strInFile);
        throw std::domain_error(errReason);
    }

    std::ofstream outStream_l (pArgs_l->m_strOutFile);
    if (!outStream_l)
    {
        std::string errReason = fmt::format ("Cannot open file: {}", pArgs_l->m_strOutFile);
        throw std::domain_error(errReason);
    }


    bool parsingSuccessful = reader.parse(in, root);
    if (!parsingSuccessful)
    {
        std::cout << "Error parsing the string" << std::endl;
    }

    Json::Value &jsType_l = root["type"];
    if (!jsType_l.isString ())
    {
        std::string errReason = fmt::format ("File has no member 'type'");
        throw std::domain_error(errReason);
    }

    if (jsType_l.asString ().compare ("MultiPolygon"))
    {
        std::string errReason = fmt::format ("Unknown 'type'");
        throw std::domain_error(errReason);
    }
    
    Json::Value &jsCoordinates_l = root["coordinates"];
    if (!jsCoordinates_l.isArray ())
    {
        std::string errReason = fmt::format ("Invalid file structure");
        throw std::domain_error(errReason);
    }

    // Iterate over the sequence elements.
    for (Json::Value::ArrayIndex indexPoly = 0; indexPoly < jsCoordinates_l.size(); indexPoly++ )
    {
        outStream_l << "none\n";  // should be the name auf the complete area, e.g. australia

        Json::Value &jsPoly_l = jsCoordinates_l[indexPoly];
        if (!jsPoly_l.isArray ())
        {
            std::string errReason = fmt::format ("Invalid file structure");
            throw std::domain_error(errReason);
        }
        for (Json::Value::ArrayIndex indexPoly2 = 0; indexPoly2 < jsPoly_l.size(); indexPoly2++ )
        {
            Json::Value &jsPoly2_l = jsPoly_l[indexPoly2];
            if (!jsPoly2_l.isArray ())
            {
                std::string errReason = fmt::format ("Invalid file structure");
                throw std::domain_error(errReason);
            }

            outStream_l << fmt::format ("{}\n", indexPoly2 + 1); // name of the polygon -> take the index number

            for (Json::Value::ArrayIndex indexPoints = 0; indexPoints < jsPoly2_l.size(); indexPoints++ )
            {
                Json::Value &jsPoint_l = jsPoly2_l[indexPoints];
            
                bool isA = jsPoint_l.isArray ();
                int is =  jsPoint_l.size ();

                if (!jsPoint_l.isArray () || jsPoint_l.size () != 2)
                {
                    std::string errReason = fmt::format ("Invalid file structure");
                    throw std::domain_error(errReason);
                }

                outStream_l << fmt::format ("    {}    {}\n", jsPoint_l[0].asDouble (), jsPoint_l[1].asDouble ());

                //fmt::print("Lat: {}\n", jsPoint_l[0].asDouble ());
            }
 
            outStream_l << fmt::format ("END\n");
        }

        outStream_l << fmt::format ("END\n");
    }

    outStream_l.close ();
}

//*************************************************************************************************

