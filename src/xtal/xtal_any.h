
#pragma once

namespace xtal{

/**
* @brief 
*
* 
*/
class Innocence{
public:

	AnyPtr operator()() const;

	AnyPtr operator()(const Param& a0) const;

	AnyPtr operator()(const Param& a0, const Param& a1) const;

	AnyPtr operator()(const Param& a0, const Param& a1, const Param& a2) const;

	AnyPtr operator()(const Param& a0, const Param& a1, const Param& a2, const Param& a3) const;

	AnyPtr operator()(const Param& a0, const Param& a1, const Param& a2, const Param& a3, const Param& a4) const;

	AtProxy operator[](const AnyPtr& key) const;

protected:

	Innocence(const char_t* str);
	Innocence(const avoid<char>::type* str);

public:

	Innocence(){ type_ = TYPE_NULL; pvalue_ = 0; }
	Innocence(u8 v){ set_i(v); }
	Innocence(u16 v){ set_i(v); }
	Innocence(i8 v){ set_i(v); }
	Innocence(i16 v){ set_i(v); }
	Innocence(int_t v){ set_i(v); }
	Innocence(float_t v){ set_f(v); }
	Innocence(Base* v){ set_p(v); }
	Innocence(bool b){ set_b(b); }
	Innocence(avoid<int>::type v){ set_i(v); }
	Innocence(avoid<float>::type v){ set_f(v); }
	
	Innocence(PrimitiveType type){
		type_ = type;
		value_ = 0;
	}

	struct noinit_t{};
	Innocence(noinit_t){}
	
protected:

	void set_null(){
		type_ = TYPE_NULL;
		pvalue_ = 0;
	}

	void set_p(Base* p){
		XTAL_ASSERT(p!=0);
		type_ = TYPE_BASE;
		pvalue_ = p;
	}
	
	void set_p(const Base* p){
		XTAL_ASSERT(p!=0);
		type_ = TYPE_BASE;
		pvalue_ = (Base*)p;
	}

	void set_i(int_t v){
		type_ = TYPE_INT;
		value_ = v;
	}

	void set_f(float_t v){
		type_ = TYPE_FLOAT;
		*(float_t*)fvalue_bytes = v;
	}

	void set_b(bool b){
		type_ = TYPE_FALSE + (int)b;
		value_ = 0;
	}

	void set_small_string(){
		type_ = TYPE_SMALL_STRING;
		value_ = 0;
	}

public:

	friend int_t type(const Innocence& v);
	friend int_t ivalue(const Innocence& v);
	friend float_t fvalue(const Innocence& v);
	friend Base* pvalue(const Innocence& v);
	friend uint_t rawvalue(const Innocence& v);
	friend bool raweq(const Innocence& a, const Innocence& b);
	friend bool rawne(const Innocence& a, const Innocence& b);
	friend bool rawlt(const Innocence& a, const Innocence& b);
	friend void swap(Innocence& a, Innocence& b);
	friend void set_null_force(Innocence& v);
	friend void set_undefined_force(Innocence& v);
	friend void copy_innocence(Innocence& v, const Innocence& u);

public:

	enum{
		SMALL_STRING_MAX = sizeof(int_t) / sizeof(char_t)
	};

protected:

	struct SmallString{
		char_t buf[SMALL_STRING_MAX];

		operator char_t*(){
			return buf;
		}
	};

	int_t type_;

	union{
		int_t value_;
		byte_t fvalue_bytes[sizeof(float_t)];
		float_t fvalue_;
		Base* pvalue_;
		SmallString svalue_;
	};
};

inline int_t type(const Innocence& v){ 
	return v.type_; 
}

inline int_t ivalue(const Innocence& v){ 
	XTAL_ASSERT(type(v)==TYPE_INT);
	return v.value_; 
}

inline float_t fvalue(const Innocence& v){ 
	XTAL_ASSERT(type(v)==TYPE_FLOAT); 
	return *(float_t*)v.fvalue_bytes; 
}

inline Base* pvalue(const Innocence& v){ 
	XTAL_ASSERT(type(v)==TYPE_BASE || type(v)==TYPE_NULL); 
	return v.pvalue_; 
}

inline uint_t rawvalue(const Innocence& v){
	return (uint_t)(v.value_);
}

inline bool raweq(const Innocence& a, const Innocence& b){
	return a.type_==b.type_ && a.value_==b.value_;
}

inline bool rawne(const Innocence& a, const Innocence& b){
	return !raweq(a, b);
}

inline bool rawlt(const Innocence& a, const Innocence& b){
	if(a.type_<b.type_)
		return true;
	if(b.type_<a.type_)
		return false;
	return a.value_<b.value_;
}

inline void swap(Innocence& a, Innocence& b){
	std::swap(a.type_, b.type_);
	std::swap(a.value_, b.value_);
}

inline void set_null_force(Innocence& v){
	v.type_ = TYPE_NULL;
	v.value_ = 0;
}

inline void set_undefined_force(Innocence& v){
	v.type_ = TYPE_UNDEFINED;
	v.value_ = 0;
}

inline void copy_innocence(Innocence& v, const Innocence& u){
	v = u;
}

/**
* @brief any
*
*/
class Any : public Innocence{
protected:

	//  Any

	Any(){}
		
	Any(noinit_t n):Innocence(n){}

	Any(const Any& v):Innocence(v){}
	
	~Any(){}

public:

	/**
	* @brief 
	*
	* vm
	*/
	void call(const VMachinePtr& vm) const;
	
	/**
	* @brief name
	*
	* vm
	*/
	void rawsend(const VMachinePtr& vm, const IDPtr& primary_key, const AnyPtr& secondary_key = (const AnyPtr&)null, const AnyPtr& self = (const AnyPtr&)null, bool inherited_too = true) const;

	/**
	* @brief name
	* 
	*
	* @retval undefined 
	* @retval undefined name  
	*/
	const AnyPtr& member(const IDPtr& primary_key, const AnyPtr& secondary_key = (const AnyPtr&)null, const AnyPtr& self = (const AnyPtr&)null, bool inherited_too = true) const;

	/**
	* @brief namevalue
	*
	*/
	void def(const IDPtr& primary_key, const AnyPtr& value, const AnyPtr& secondary_key = (const AnyPtr&)null, int_t accessibility = 0) const;

	/**
	* @brief 
	*
	*/
	const ClassPtr& get_class() const;

	/**
	* @brief 
	*
	*/
	int_t to_i() const;
	
	/**
	* @brief 
	*
	*/
	float_t to_f() const;
	
	/**
	* @brief 
	*
	*/
	StringPtr to_s() const;

	/**
	* @brief 
	*
	*/
	ArrayPtr to_a() const;

	/**
	* @brief 
	*
	*/
	MapPtr to_m() const;
	
	/**
	* @brief 
	*
	*/
	StringPtr object_name(int_t depth = -1) const;

	/**
	* @brief klass
	*
	*/
	bool is(const AnyPtr& klass) const;
		
	/**
	* @brief klass
	*
	*/
	bool is_inherited(const AnyPtr& klass) const;

	/**
	* @brief 
	*
	*/
	int_t object_name_force() const;
	
	/**
	* @brief 
	*
	* 
	* @param name 
	* @param force 
	* @param parent 
	*/
	void set_object_name(const StringPtr& name, int_t force, const AnyPtr& parent) const;

	/**
	* @brief 
	*
	*/
	uint_t hashcode() const;

	/**
	* @brief println
	* @return 
	*/
	AnyPtr p() const;

	/**
	* @brief name
	*/
	SendProxy send(const IDPtr& name, const AnyPtr& secondary_key = (const AnyPtr&)null) const;

	AnyPtr s_save() const;

	void s_load(const AnyPtr& v) const;

	AnyPtr serial_save(const ClassPtr& cls) const;

	void serial_load(const ClassPtr& cls, const AnyPtr& v) const;

	/**
	* @brief 
	*
	*/
	const AnyPtr& self() const{
		return (const AnyPtr&)*this;
	}

	MultiValuePtr to_mv() const;

	MultiValuePtr flatten_mv() const;

	MultiValuePtr flatten_all_mv() const;
};

AnyPtr operator +(const AnyPtr& a);
AnyPtr operator -(const AnyPtr& a);
AnyPtr operator ~(const AnyPtr& a);

AnyPtr operator +(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator -(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator *(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator /(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator %(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator |(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator &(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator ^(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator >>(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator <<(const AnyPtr& a, const AnyPtr& b);

AnyPtr operator ==(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator !=(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator <(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator >=(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator >(const AnyPtr& a, const AnyPtr& b);
AnyPtr operator <=(const AnyPtr& a, const AnyPtr& b);

AnyPtr& operator +=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator -=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator *=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator /=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator %=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator |=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator &=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator ^=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator >>=(AnyPtr& a, const AnyPtr& b);
AnyPtr& operator <<=(AnyPtr& a, const AnyPtr& b);

void print_result_of_cache();

}
