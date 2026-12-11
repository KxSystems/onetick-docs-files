#ifndef CUSTOM_CONFIG_PARSER_H
#define CUSTOM_CONFIG_PARSER_H

#include <string>
#include <list>

struct config
{
	std::string hostname;
	std::list <std::string> services;
};

class ConfigParser
{
	std::string config_filename;
		
	public:
	ConfigParser(const std::string& cfg_filename);
	ConfigParser();
	~ConfigParser();
	void set_cfg_file_name(const std::string& cfg_filename);
	void get_configuration(config& cfgs); 
	void parse_config_file(config& cfgs); 
	void parse_line(int line_number, std::string& line, config& cfgs);
};

#endif // CUSTOM_CONFIG_PARSER_H

