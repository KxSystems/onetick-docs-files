//################################################################
//
//        InfoCallback.cpp
// Implementation of class InfoCallback
//
//################################################################

#include "InfoCallback.h"
#include "ExampleUtil.h"

#include <iostream>

InfoCallback::InfoCallback(const std::string& tz, const std::string& n)
{
    timezone = tz;
    if(!n.empty())
    {
        name = n;
        name.append(": ");
    }
}

omd::EventProcessor::OutputCallback* InfoCallback::replicate() const
{
    InfoCallback *cb = new InfoCallback(this->timezone.c_str());
    cb->name = name;
	return cb;
}
void InfoCallback::destroy()
{
	delete this;
}

void  InfoCallback::process_callback_label (char const *l)
{
    label.assign(l);
    std::cout << name << "Processing callback label " << label << std::endl;
    if(!label.empty())
    {
        label.append(": ");
    }
}

void InfoCallback::process_symbol_name(char const *symbol_name)
{
    std::cout << name << label << "Processing symbol name: " << symbol_name << std::endl;
    symbol.assign(symbol_name);
}

void  InfoCallback::process_symbol_group_name (char const *symbol_group_name)
{
    std::cout << name << label << "Processing symbol group name: " << symbol_group_name << std::endl;
}

void  InfoCallback::process_tick_type (omd::tick_type_t const &tick_type)
{
    std::cout << name << label << "Processing tick_type: " << omd_tick_type_get_tick_type_spec(tick_type) << std::endl;
}

void InfoCallback::process_tick_descriptor(const omd::TickDescriptor & tick_descriptor)
{
    std::cout << name << label << "Processing tick descriptor: " << std::endl;
    for (int i = 0; i < tick_descriptor.get_num_of_fields(); ++i)
    {
		omd::TickField field = tick_descriptor.get_field(i);
        std::cout << "   " << field.get_name() << " type: " << ExampleUtil::dataType2String(field.get_type()) << " size: " << field.get_size()<< std::endl;
    }
}

void InfoCallback::process_event(const omd::Tick& tick, const omd::timeval_t& time)
{
    std::string strt = ExampleUtil::secs2String(time.tv_sec, time.tv_usec/10, timezone.c_str());
    std::cout << name << label << "Processing tick: " << strt << " " << " " << symbol << std::endl;
    for (int i = 0; i < tick.get_num_of_fields(); ++i)
    {
        switch(tick.get_type(i))
        {
            case omd::DataType::TYPE_INT8:
            case omd::DataType::TYPE_INT16:
            case omd::DataType::TYPE_INT32:
            case omd::DataType::TYPE_UINT32:
			    std::cout << tick.get_int(i) << " ";
                break;
            case omd::DataType::TYPE_INT64:
			    std::cout << tick.get_int64(i) << " ";
                break;
            case omd::DataType::TYPE_STRING:
//add support for TYPE_STRING_VARLEN
            {
                std::string str;
                omd_Tick_get_string_by_index(tick,i, str);
			    std::cout << str.c_str() << " ";
                break;
            }
            case omd::DataType::TYPE_FLOAT:
            case omd::DataType::TYPE_DOUBLE:
			    std::cout << tick.get_double(i) << " ";
                break;
            case omd::DataType::TYPE_TIME32:
            {
                omd::OT_int64 time_yyyymmddhhmmss=omd::gmt_seconds_to_YYYYMMDDhhmmss(tick.get_int(i), timezone.c_str());
			    std::cout << time_yyyymmddhhmmss << " ";
                break;
            }
            case omd::DataType::TYPE_TIME_MSEC64:
            case omd::DataType::TYPE_TIME_NSEC64:
            {
				omd::OT_int64 time_yyyymmddhhmmss=omd::gmt_seconds_to_YYYYMMDDhhmmss(tick.get_int64(i), timezone.c_str());
			    std::cout << time_yyyymmddhhmmss << " ";
                break;
            }
            default:
            {
		        std::string value;
                omd_Tick_get_string_by_index(tick,i, value);
		        std::cout << value.c_str() << " ";
            }
        }
    }
	std::cout << std::endl;
}

void  InfoCallback::process_error (int error_code, char const *error_msg)
{
    std::cout << name << "Processing error: " << error_code << " " << error_msg << std::endl;
}

void  InfoCallback::process_sorting_order (bool sorted_by_time_flag) 
{
    std::cout << name << label << "Processing sorting order: sorted_by_time flag is ";
	if(!sorted_by_time_flag)
		std::cout << "not ";
	std::cout << "set" << std::endl;
}

void  InfoCallback::process_data_quality_change (char const *symbol_name, omd::DataQualityType data_quality, struct omd::timeval_t const &time) 
{
    std::cout << name << label << "Processing data_quality_change: symbol: " << symbol_name << " data quality type: " << ExampleUtil::dataQualityType2String(data_quality);
    omd::OT_int64 time_yyyymmddhhmmss=omd::gmt_seconds_to_YYYYMMDDhhmmss(time.tv_sec, timezone.c_str());
	std::cout << " time: " << time_yyyymmddhhmmss << std::endl;
}

void InfoCallback::done()
{
    std::cout << name << label << "Done: " << symbol << std::endl;
}


