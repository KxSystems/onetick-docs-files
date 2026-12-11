//################################################################
//
//        PageInfoCallback.cpp
//
//################################################################

#include "PageInfoCallback.h"
#include "ExampleUtil.h"

#include <iostream>
#include <stdlib.h>

PageInfoCallback::PageInfoCallback(const std::string& name_param, const std::string& tz, const std::string& row_field_name_prefix_param, const std::string& page_separator_param, bool debug_param)
    : timezone(tz)
      , name(name_param)
      , row_field_name_prefix(row_field_name_prefix_param)
      , debug(debug_param)
      , page_separator(page_separator_param)
{
    if(!name.empty())
    {
        name.append(": ");
    }
}

omd::EventProcessor::OutputCallback* PageInfoCallback::replicate() const
{
    PageInfoCallback *cb = new PageInfoCallback(this->name, this->timezone, this->row_field_name_prefix, this->page_separator, this->debug);
	return cb;
}

void PageInfoCallback::destroy()
{
	delete this;
}

void  PageInfoCallback::process_callback_label (char const *l)
{
    label.assign(l);
    if (this->debug)
    {
        std::cout << name << "Processing callback label " << label << std::endl;
    }
    if(!label.empty())
    {
        label.append(": ");
    }
}

void PageInfoCallback::process_symbol_name(char const *symbol_name)
{
    if (this->debug)
    {
        std::cout << name << label << "Processing symbol name: " << symbol_name << std::endl;
    }
    symbol.assign(symbol_name);
}

void PageInfoCallback::process_tick_descriptor(const omd::TickDescriptor & tick_descriptor)
{
    if (this->debug)
    {
        std::cout << name << label << "Processing tick descriptor: " << std::endl;
    }

    this->row_indices.clear();
    for (int i = 0; i < tick_descriptor.get_num_of_fields(); ++i)
    {
		omd::TickField field = tick_descriptor.get_field(i);
        if (this->debug)
        {
            std::cout << "   " << field.get_name() << " type: " << ExampleUtil::dataType2String(field.get_type()) << " size: " << field.get_size()<< std::endl;
        }
        if (strncmp(field.get_name(), this->row_field_name_prefix.c_str(), this->row_field_name_prefix.size()) == 0)
        {
            const char* p = field.get_name()+this->row_field_name_prefix.size();
            char* end;
            int rowno = strtol(p, &end, 10);
            if (rowno == 0 || end == p)
            {
                std::cerr << "Invalid row number" << p << std::endl;
                continue;
            }

            if (this->row_indices.insert(row_indices_t::value_type(rowno, i)).second == false)
            {
                std::cerr << "Duplicate row number:" << rowno << std::endl;
            }
        }
    }
    row_indices_t::const_iterator it = this->row_indices.begin();
    row_indices_t::const_iterator end_it = this->row_indices.end();

    if (this->debug)
    {
        std::cout << "Row fields: prefix:" << row_field_name_prefix << " ";
        for ( ; it != end_it; ++it)
        {
            std::cout << it->first << " ";
        }
        std::cout << std::endl;
    }
}

void PageInfoCallback::process_event(const omd::Tick& tick, const omd::timeval_t& time)
{
    std::string strt = ExampleUtil::secs2String(time.tv_sec, time.tv_usec/1000, timezone.c_str());
    std::cout << name << label << "Processing tick: " << strt << " " << " " << symbol << std::endl;
    row_indices_t::const_iterator it = this->row_indices.begin();
    row_indices_t::const_iterator end_it = this->row_indices.end();
    for ( ; it != end_it; ++it)
    {
        std::string value;
        tick.field_as_string(it->second, value);
        std::cout << value << std::endl;
    }
    std::cout << this->page_separator;
	std::cout << std::endl;
}

void  PageInfoCallback::process_error (int error_code, char const *error_msg)
{
    if (this->debug)
    {
        std::cout << name << "Processing error: " << error_code << " " << error_msg << std::endl;
    }
}

void PageInfoCallback::done()
{
    std::cout << name << label << "Done: " << symbol << std::endl;
}


