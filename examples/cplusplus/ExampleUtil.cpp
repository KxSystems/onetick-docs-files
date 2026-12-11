//################################################################
//
//        ExampleUtil.cpp
// Implementation of class ExampleUtil
//
//################################################################


#include "ExampleUtil.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <sstream>
#include <iomanip>

ExampleUtil::CmdLine::CmdLine(int argc, const char* argv[])
{
	std::string param;
	for (int i=0; i<argc; ++i)
	{
		if(argv[i][0] == '-')
		{
			param.assign(&argv[i][1]);
			insert(value_type(param, mapped_type()));
		}
		else
		{
			if(param.empty())
			{
				continue;
			}
			iterator iter = find(param);
			iter->second.push_back(std::string(argv[i][0] == '\\' ? &argv[i][1]:argv[i]));
		}
	}
}

int ExampleUtil::CmdLine::getParam(std::string param_name, bool is_mandatory) const
{
	const_iterator iter = find(param_name);
	if(iter == end())
	{
		if(is_mandatory)
		{
			std::stringstream s;
			s << "Mandatory parameter "<< param_name.c_str() << " is missing";
			throw Exception(s.str());
		}
		else
		{
			return -1;
		}
	}
	return (int)iter->second.size();
}

std::string ExampleUtil::CmdLine::getValue(std::string param_name) const
{
	return getValue(param_name,0);
}

std::string ExampleUtil::CmdLine::getValue(std::string param_name, std::string def) const
{
	return getValue(param_name, 0, def);
}

std::string ExampleUtil::CmdLine::getValue(std::string param_name, int n) const
{
	const_iterator iter = find(param_name);
	if(iter == end())
	{
		std::stringstream s;
		s << "Mandatory parameter "<< param_name.c_str() << " is missing";
		throw Exception(s.str());
	}
	if(n>=0 && (size_type)n<iter->second.size())
	{
		return iter->second.at(n);
	}
	std::stringstream s;
	s << "Value for parameter "<< param_name.c_str() << " is missing";
	throw Exception(s.str());
}


std::string ExampleUtil::CmdLine::getValue(std::string param_name, int n, std::string def) const
{
	const_iterator iter = find(param_name);
	if (iter == end())
	{
		return def;
	}
	if(n>=0 && (size_type)n<iter->second.size())
	{
		return iter->second.at(n);
	}
	return def;
}

void ExampleUtil::CmdLine::print(std::ostream& os) const
{
	for (const_iterator iter = begin(); iter != end(); ++iter)
	{
		os << iter->first.c_str() << " : ";
		for (mapped_type::const_iterator iter2=iter->second.begin(); iter2 != iter->second.end(); ++iter2)
		{
			os << (*iter2).c_str() << " ";
		}
		os << std::endl;
	}
}

std::string ExampleUtil::dataType2String(omd::DataType::data_type_t type)
{
    switch(type)
    {
        case omd::DataType::TYPE_INT8:
            return "INT8";
        case omd::DataType::TYPE_INT16:
            return "INT16";
        case omd::DataType::TYPE_INT32:
            return "INT32";
        case omd::DataType::TYPE_INT64:
            return "INT64";
        case omd::DataType::TYPE_STRING:
            return "STRING";
        case omd::DataType::TYPE_VARSTRING:
            return "VARSTRING";
        case omd::DataType::TYPE_FLOAT:
            return "FLOAT";
        case omd::DataType::TYPE_DOUBLE:
            return "DOUBLE";
        case omd::DataType::TYPE_UINT32:
            return "UINT32";
        case omd::DataType::TYPE_TIME32:
            return "TIME32";
        case omd::DataType::TYPE_TIME_MSEC64:
            return "TIME_MSEC64";
        case omd::DataType::TYPE_TIME_NSEC64:
            return "TIME_NSEC64";
        case omd::DataType::TYPE_MSEC_DAY_OFFSET:
            return "MSEC_DAY_OFFSET";
        case omd::DataType::TYPE_VARIABLE:
            return "VARIABLE";
        case omd::DataType::TYPE_VARIABLE_NUMERIC:
            return "VARIABLE_NUMERIC";
        default:
            return "TYPE_UNKNOWN";
    }
}

std::string ExampleUtil::dataQualityType2String(omd::DataQualityType type)
{
    switch(type)
    {
		case omd::QUALITY_OK:
			return "OK";
		case omd::QUALITY_STALE:
            return "STALE";
		case omd::QUALITY_MISSING:
            return "MISSING";
		case omd::QUALITY_PATCHED:
            return "PATCHED";
		case omd::QUALITY_MOUNT_BAD:
            return "MOUNT_BAD";
		case omd::QUALITY_DISCONNECT:
            return "DISCONNECT";
		case omd::QUALITY_COLLECTOR_FAILURE:
            return "COLLECTOR_FAILURE";
		case omd::QUALITY_DELAY_STITCHING_WITH_RT:
            return "QUALITY_DELAY_STITCHING_WITH_RT";
		case omd::QUALITY_OK_STITCHING_WITH_RT:
            return "QUALITY_OK_STITCHING_WITH_RT";
		default:
            return "UNKNOWN";
	}
}

omd::OT_int64 ExampleUtil::string2Secs(const std::string& tstr, const char* tz)
{
    omd::OT_int64 tt = (omd::OT_int64)atof(tstr.c_str());
    return omd::YYYYMMDDhhmmss_to_gmt_seconds(tt, tz);
}

std::string ExampleUtil::secs2String(omd::OT_int64 sec, omd::OT_int64 msec, const char* tz)
{
    omd::OT_int64 tt = omd::gmt_seconds_to_YYYYMMDDhhmmss(sec, tz);
    std::stringstream (strt);
    strt << tt << '.' << std::setfill('0') << std::setw(3) << (int)msec;
    return strt.str();
}




