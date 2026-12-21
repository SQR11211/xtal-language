
#pragma once

namespace xtal{

class Base{
public:

	/**
	* @brief 
	*
	* vm
	*/
	virtual void call(const VMachinePtr& vm);
	
	/**
	* @brief name
	* 
	*
	* @retval undefined 
	* @retval undefined name  
	*/
	const AnyPtr& member(const IDPtr& primary_key, const AnyPtr& secondary_key = (const AnyPtr& )null, const AnyPtr& self = (const AnyPtr& )null, bool inherited_too = true);

	/**
	* @brief name
	*
	* vm
	*/
	void rawsend(const VMachinePtr& vm, const IDPtr& primary_key, const AnyPtr& secondary_key = (const AnyPtr& )null, const AnyPtr& self = (const AnyPtr& )null, bool inherited_too = true);

	/**
	* @brief namevalue
	*
	*/
	virtual void def(const IDPtr& primary_key, const AnyPtr& value, const AnyPtr& secondary_key = (const AnyPtr&)null, int_t accessibility = 0);

	/**
	* @brief 
	*
	*/
	const ClassPtr& get_class(){ return *(const ClassPtr*)&class_; }

	/**
	* @brief 
	*
	*/
	int_t to_i();
	
	/**
	* @brief 
	*
	*/
	float_t to_f();
	
	/**
	* @brief 
	*
	*/
	StringPtr to_s();

	/**
	* @brief 
	*
	*/
	ArrayPtr to_a();

	/**
	* @brief 
	*
	*/
	MapPtr to_m();

	/**
	* @brief cls
	*
	*/
	bool is(const AnyPtr& klass);

	/**
	* @brief name
	* 
	*
	* @retval null 
	* @retval null name  
	*/
	virtual const AnyPtr& do_member(const IDPtr& primary_key, const AnyPtr& secondary_key = (const AnyPtr&)null, const AnyPtr& self = (const AnyPtr&)null, bool inherited_too = true);

	/**
	* @brief 
	*
	*/
	virtual StringPtr object_name(int_t depth = -1);
		
	/**
	* @brief 
	*
	*/
	virtual int_t object_name_force();
	
	/**
	* @brief 
	*
	* 
	* @param name 
	* @param force 
	* @param parent 
	*/
	virtual void set_object_name(const StringPtr& name, int_t force, const AnyPtr& parent);

	/**
	* @brief 
	*
	*/
	virtual uint_t hashcode();

	/**
	* @brief println
	* @return 
	*/
	AnyPtr p();

public:

	SendProxy send(const IDPtr& primary_key, const AnyPtr& secondary_key = (const AnyPtr&)null);

public:
	
	Base();

	Base(const Base& b);

	Base& operator =(const Base& b);

	virtual ~Base();
			
public:
	
	static void* operator new(size_t size){ return user_malloc(size); }
	static void operator delete(void* p){}

	static void* operator new(size_t size, size_t add){ return user_malloc(size+add); }
	static void operator delete(void* p, size_t add){}
	
	static void* operator new(size_t, void* p){ return p; }
	static void operator delete(void*, void*){}

public:

	enum{
		XTAL_INSTANCE_FLAG_BIT = 1 << (sizeof(uint_t)*8-1),
		REF_COUNT_MASK = ~(XTAL_INSTANCE_FLAG_BIT)
	};

	InstanceVariables* instance_variables(){ return instance_variables_; }
	void make_instance_variables();

	uint_t ref_count(){ return ref_count_ & REF_COUNT_MASK; }
	void add_ref_count(int_t rc){ ref_count_ += rc; }
	void inc_ref_count(){ ++ref_count_; }
	void dec_ref_count(){ --ref_count_; }

	void set_class(const ClassPtr& c);

	virtual void visit_members(Visitor& m);

	bool is_xtal_instance(){ return (ref_count_ & XTAL_INSTANCE_FLAG_BIT)!=0; }
	void set_xtal_instance_flag(){ ref_count_ |= XTAL_INSTANCE_FLAG_BIT; }
	
private:

	// 
	uint_t ref_count_;

	// 
	InstanceVariables* instance_variables_;

	// 
	Innocence class_;
	
private:

	friend void gc();
	friend void full_gc();
	friend void initialize();
};

class GCObserver : public Base{
public:
	GCObserver();
	GCObserver(const GCObserver& v);
	virtual ~GCObserver();
	virtual void before_gc(){}
	virtual void after_gc(){}
};

}

