
#pragma once

namespace xtal{ namespace debug{

class Info : public Base{
public:

	int_t kind(){ return kind_; } 
	int_t line(){ return line_; }
	StringPtr file_name(){ return file_name_; }
	StringPtr fun_name(){ return fun_name_; }
	FramePtr local_variables(){ return local_variables_; }

	void set_kind(int_t v){ kind_ = v; }
	void set_line(int_t v){ line_ = v; }
	void set_file_name(const StringPtr& v){ file_name_ = v; }
	void set_fun_name(const StringPtr& v){ fun_name_ = v; }
	void set_local_variables(const FramePtr& v){ local_variables_ = v; }

	SmartPtr<Info> clone(){
		return xnew<Info>(*this);
	}

private:

	void visit_members(Visitor& m);

	int_t kind_;
	int_t line_;
	StringPtr file_name_;
	StringPtr fun_name_;
	FramePtr local_variables_;
};


/**
* @brief 
* 
* 
*/
void enable();

/**
* @brief 
*/
void disable();

/**
* @brief 
*/
bool is_enabled();

/**
* @brief 
*/
void set_line_hook(const AnyPtr& hook);

/**
* @brief 
*/
void set_call_hook(const AnyPtr& hook);

/**
* @brief return
*/
void set_return_hook(const AnyPtr& hook);

/**
* @brief set_line_hook
*/
AnyPtr line_hook();

/**
* @brief set_call_hook
*/
AnyPtr call_hook();

/**
* @brief set_return_hook
*/
AnyPtr return_hook();

}}
