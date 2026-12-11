#include "client_lib/onetick.h"
#include "client_lib/OneTickLibVersionCheck.h"
#include <queue>
#include <cstring>

#include <math.h>
#include <float.h>

namespace
{
	inline bool my_isnan(double value)
	{
		return value != value;
	}
}

/// Simple hill-climbing
class OptimizerTest : public omd::BackTestingParameterOptimizer
{
	omd::OT_string m_profit_field;
	parameter_set_t best_node;
	double best_value;
	int queue_size;

	double get_value(const parameter_set_t& first)
	{
		if(first.get_statistics().get_statistics_tick() == 0)
		{
			return -DBL_MAX;
		}
		double profit = first.get_statistics().get_statistics_tick()->get_double(m_profit_field.c_str());
		if(my_isnan(profit))
		{
			return -DBL_MAX;
		}
		return profit;
	}

	void get_neighbours(const parameter_set_t& parameter_set, parameter_sets_t* neighbours)
	{
		neighbours->push_back(parameter_set_t());
		const string_vector_t& parameter_names = get_parameter_names();
		string_vector_t::const_iterator param_name_it = parameter_names.begin();
		for(; param_name_it != parameter_names.end(); ++param_name_it)
		{
			parameter_value_t initial_value = parameter_set.get_value(*param_name_it);
			parameter_value_t next_value = initial_value.get_next();
			parameter_value_t previous_value = initial_value.get_previous();
			parameter_sets_t temp;
			temp.reserve(neighbours->size() * 2);
			parameter_sets_t::iterator it = neighbours->begin();
			if(next_value.is_valid() == true)
			{
				for(; it != neighbours->end(); ++it)
				{
					parameter_set_t node = *it;
					node.set_value(*param_name_it, next_value);
					temp.push_back(node);
				}
				it = neighbours->begin();
			}
			if(previous_value.is_valid() == true)
			{
				for(; it != neighbours->end(); ++it)
				{
					parameter_set_t node = *it;
					node.set_value(*param_name_it, previous_value);
					temp.push_back(node);
				}
			}
			if(temp.empty() == false)
			{
				temp.swap(*neighbours);
			}
			else
			{
				for(; it != neighbours->end(); ++it)
				{
					it->set_value(*param_name_it, initial_value);
				}
			}
		}
	}

	bool process_node(const parameter_set_t* input_node, parameter_sets_t& output_nodes) /// Call is mutex protected
	{
		if(input_node == 0)
		{
			for(string_vector_t::const_iterator param_name_it = get_parameter_names().begin(); param_name_it != get_parameter_names().end(); ++param_name_it)
			{
				const string_vector_t& value_set = get_value_set(*param_name_it);
				best_node.set_value(*param_name_it, parameter_value_t(value_set, value_set.size() / 2));
			}
			output_nodes.push_back(best_node);
			queue_size = 1;
			return false;
		}
		--queue_size;
		double applicant = get_value(*input_node);
		if(applicant > best_value)
		{
			best_value = applicant;
			best_node = *input_node;
			get_neighbours(*input_node, &output_nodes);
			queue_size += output_nodes.size();
			return false;
		}
		else if(queue_size > 0)
		{
			return false;
		}
		output_nodes.push_back(best_node);
		return true;
	}

	virtual int get_number_of_threads() const
	{
		return 0; ///max possible
	}

public:
	OptimizerTest(omd::NameValuePairs const &name_value_pairs)
		: best_value(-DBL_MAX)
		, queue_size(0)
	{
		int size = name_value_pairs.size();
		for(int i = 0; i < size; ++i)
		{
			const omd::NameValuePair& pair = name_value_pairs.get_name_value_pair(i);
			if(std::strcmp(pair.get_name(), "FIELD_TO_MAXIMIZE") == 0)
			{
				m_profit_field = pair.get_value();
				return;
			}
		}
		std::string ex("Parameter optimization algorithm expects parameter FIELD_TO_MAXIMIZE.");
		throw(omd::Exception(ex.c_str()));
	}

};

#ifdef _WIN32
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT
#endif //_WIN32

extern "C" DLL_EXPORT omd::BackTestingParameterOptimizer* get_optimizer(const omd::NameValuePairs& name_value_pairs)
{
	ONE_TICK_LIB_VERSION_CHECK_FOR_MODULE("optimizer_sample");
	return new OptimizerTest(name_value_pairs);
}

extern "C" DLL_EXPORT void delete_optimizer(omd::BackTestingParameterOptimizer* optimizer)
{
	delete optimizer;
}
