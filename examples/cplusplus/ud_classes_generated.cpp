#include "client_lib/onetick.h"
#include "client_lib/OneTickUDStateVarTypeFactory.h"
#include <string>


#include "ud_classes.h"

class SimpleMatrixWrapper : public omd::CustomStateVarType
{
public:
	SimpleMatrixWrapper(void) : impl(NULL)
	{
	}
	~SimpleMatrixWrapper(void)
	{
		delete impl;
	}
	const char* get_type_name() const
	{
		return "OMD.SimpleMatrix";
	}
	SimpleMatrix *get_impl() const
	{
		return this->impl;
	}
	void set_impl(SimpleMatrix* impl_param)
	{
		this->impl = impl_param;
	}
	void *get_impl_as_void_ptr() const
	{
		return reinterpret_cast<void *>(this->impl);
	}

private:
	SimpleMatrix *impl;
};

class SimpleMatrixCreator : public omd::UDStateVarTypeCreator
{
public:
	virtual omd::CustomStateVarType *create(char const *function_name) const
	{
		return new SimpleMatrixWrapper;
	}
	virtual void destroy(omd::CustomStateVarType* ptr) const
	{
		delete ptr;
	}
};

class UdFunctionSimpleMatrixSimpleMatrix : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixSimpleMatrix()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		int onetick_reserved_var_name_argument_0 = params[1].get_long_result();
		int onetick_reserved_var_name_argument_1 = params[2].get_long_result();
		self_wrapper->set_impl(new SimpleMatrix(onetick_reserved_var_name_argument_0, onetick_reserved_var_name_argument_1));
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixSimpleMatrixCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixSimpleMatrix;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixrows : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixrows()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		omd::OT_int64 onetick_reserved_var_name_result = self->rows();
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixrowsCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixrows;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixcols : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixcols()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		omd::OT_int64 onetick_reserved_var_name_result = self->cols();
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixcolsCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixcols;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixresize : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixresize()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		int onetick_reserved_var_name_argument_0 = params[1].get_long_result();
		int onetick_reserved_var_name_argument_1 = params[2].get_long_result();
		self->resize(onetick_reserved_var_name_argument_0, onetick_reserved_var_name_argument_1);
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixresizeCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixresize;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixscale : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixscale()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		double onetick_reserved_var_name_argument_0 = params[1].get_double_result();
		self->scale(onetick_reserved_var_name_argument_0);
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixscaleCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixscale;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixcopy : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixcopy()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		SimpleMatrixWrapper* argument_wrapper_0 = dynamic_cast<SimpleMatrixWrapper*>(params[1].get_object());
		if (argument_wrapper_0 == NULL)
		{
			throw omd::Exception("Parameter 1 of function SimpleMatrix.copy is of unknown type");
		}
		SimpleMatrix& onetick_reserved_var_name_argument_0 = *argument_wrapper_0->get_impl();
		self->copy(onetick_reserved_var_name_argument_0);
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixcopyCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixcopy;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixfill : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixfill()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		double onetick_reserved_var_name_argument_0 = params[1].get_double_result();
		self->fill(onetick_reserved_var_name_argument_0);
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixfillCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixfill;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixget_value : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixget_value()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_DOUBLE;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		int onetick_reserved_var_name_argument_0 = params[1].get_long_result();
		int onetick_reserved_var_name_argument_1 = params[2].get_long_result();
		double onetick_reserved_var_name_result = self->get_value(onetick_reserved_var_name_argument_0, onetick_reserved_var_name_argument_1);
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixget_valueCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixget_value;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixset_value : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixset_value()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		int onetick_reserved_var_name_argument_0 = params[1].get_long_result();
		int onetick_reserved_var_name_argument_1 = params[2].get_long_result();
		double onetick_reserved_var_name_argument_2 = params[3].get_double_result();
		self->set_value(onetick_reserved_var_name_argument_0, onetick_reserved_var_name_argument_1, onetick_reserved_var_name_argument_2);
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixset_valueCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixset_value;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixadd : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixadd()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		SimpleMatrixWrapper* argument_wrapper_0 = dynamic_cast<SimpleMatrixWrapper*>(params[1].get_object());
		if (argument_wrapper_0 == NULL)
		{
			throw omd::Exception("Parameter 1 of function SimpleMatrix.add is of unknown type");
		}
		SimpleMatrix& onetick_reserved_var_name_argument_0 = *argument_wrapper_0->get_impl();
		self->add(onetick_reserved_var_name_argument_0);
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixaddCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixadd;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixmul : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixmul()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		SimpleMatrixWrapper* argument_wrapper_0 = dynamic_cast<SimpleMatrixWrapper*>(params[1].get_object());
		if (argument_wrapper_0 == NULL)
		{
			throw omd::Exception("Parameter 1 of function SimpleMatrix.mul is of unknown type");
		}
		SimpleMatrix& onetick_reserved_var_name_argument_0 = *argument_wrapper_0->get_impl();
		self->mul(onetick_reserved_var_name_argument_0);
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixmulCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixmul;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

class UdFunctionSimpleMatrixtranspose : public omd::UDFunction
{
public:
	UdFunctionSimpleMatrixtranspose()
	{
	}
	virtual omd::UDFunctionParam::value_type_t return_value_type() const
	{
		return omd::UDFunctionParam::TYPE_LONG;
	}
	virtual void validate_params(omd::UDFunctionParam const *params, int param_count)
	{
	}

	virtual void compute(omd::UDFunctionParam const *params, int param_count, tick_state_t const *tick_state,omd::UDFunctionResult &result_obj)
	{
		SimpleMatrixWrapper* self_wrapper = dynamic_cast<SimpleMatrixWrapper*>(params[0].get_object());
		SimpleMatrix* self = self_wrapper->get_impl();
		self->transpose();
		omd::OT_int64 onetick_reserved_var_name_result = 0;
		result_obj.set_result(onetick_reserved_var_name_result);
	}
	virtual bool modifies_its_parameters() const
	{
		return false;
	}
	
private:
	std::string string_result;
};

class UdFunctionSimpleMatrixtransposeCreator : public omd::UDFunctionCreator
{
public:
	virtual class omd::UDFunction *create(char const *function_name) const
	{
		return new UdFunctionSimpleMatrixtranspose;
	}
	virtual void destroy(omd::UDFunction *ud_function) const
	{
		delete ud_function;
	}
};

extern "C" _OMD_USER_DLL_ENTRY_POINT void register_functions(omd::UDFunctionFactory* function_factory)
{
	function_factory->add_function_creator("OMD.SimpleMatrix.INIT", UdFunctionSimpleMatrixSimpleMatrixCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.rows", UdFunctionSimpleMatrixrowsCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.cols", UdFunctionSimpleMatrixcolsCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.resize", UdFunctionSimpleMatrixresizeCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.scale", UdFunctionSimpleMatrixscaleCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.copy", UdFunctionSimpleMatrixcopyCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.fill", UdFunctionSimpleMatrixfillCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.get_value", UdFunctionSimpleMatrixget_valueCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.set_value", UdFunctionSimpleMatrixset_valueCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.add", UdFunctionSimpleMatrixaddCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.mul", UdFunctionSimpleMatrixmulCreator());
	function_factory->add_function_creator("OMD.SimpleMatrix.transpose", UdFunctionSimpleMatrixtransposeCreator());
}

extern "C" _OMD_USER_DLL_ENTRY_POINT void register_ud_types(omd::UDStateVarTypeFactory* state_var_type_factory)
{
	state_var_type_factory->add_state_var_type_creator("OMD.SimpleMatrix", SimpleMatrixCreator());
}
