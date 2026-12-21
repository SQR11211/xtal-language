
#pragma once

namespace xtal{

/**
* @brief 
*
*/
class Array : public Base{
public:

	/**
	* @brief size 
	*
	*/
	Array(int_t size = 0);

	Array(const AnyPtr* first, const AnyPtr* end);

	/**
	* @brief 
	*/
	Array(const Array& v);

	/**
	* @brief 
	*/
	Array& operator =(const Array& v);

	/**
	* @brief 
	*/
	~Array();

	/**
	* @brief 
	*
	*/
	uint_t size(){
		return size_;
	}

	/**
	* @brief 
	*/
	void resize(int_t sz);

	/**
	* @brief 
	*
	*/
	uint_t length(){
		return size_;
	}

	/**
	* @brief i
	*
	*/
	const AnyPtr& at(int_t i){
		return values_[i];
	}

	/**
	* @brief i
	*
	*/
	void set_at(int_t i, const AnyPtr& v){
		values_[i] = v;
	}

	/**
	* @brief i
	*
	*/
	const AnyPtr& op_at(int_t i);

	/**
	* @brief i
	*
	*/
	void op_set_at(int_t i, const AnyPtr& v);

	/**
	* @brief 
	*
	*/
	void push_front(const AnyPtr& v){
		insert(0, v);
	}

	/**
	* @brief 
	*
	*/
	void pop_front(){
		erase(0);
	}

	/**
	* @brief 
	*
	*/
	void push_back(const AnyPtr& v);

	/**
	* @brief 
	*
	*/
	void pop_back();

	/**
	* @brief 
	*
	*/
	const AnyPtr& front(){
		return op_at(0);
	}

	/**
	* @brief 
	*
	*/
	const AnyPtr& back(){
		return op_at(size()-1);
	}

	/**
	* @brief in
	*
	*/
	ArrayPtr slice(int_t i, int_t n = 1);
	
	/**
	* @brief indexn
	*
	*/
	ArrayPtr splice(int_t i, int_t n = 1);

	/**
	* @brief in
	*
	*/
	void erase(int_t i, int_t n = 1);

	/**
	* @brief i
	*
	*/
	void insert(int_t i, const AnyPtr& v);

	/**
	* @brief 
	*
	*/
	AnyPtr reverse();
	
	/**
	* @brief 
	*
	*/
	ArrayPtr clone();

	/**
	* @brief 
	*
	*/
	ArrayPtr cat(const ArrayPtr& a);

	/**
	* @brief 
	*
	*/
	ArrayPtr cat_assign(const ArrayPtr& a);
	
	/**
	* @brief 
	*
	* @param sep 
	*/
	StringPtr join(const StringPtr& sep);

	/**
	* @brief 
	*
	*/
	StringPtr to_s();

	/**
	* @brief 
	*
	*/
	ArrayPtr to_a(){
		return from_this(this);
	}

	bool op_eq(const ArrayPtr& other);

	/**
	* @brief 
	*
	*/
	bool empty(){
		return size_ == 0;
	}

	/**
	* @brief 
	*
	*/
	void clear();

	/**
	* @brief Iterator
	*
	*/
	AnyPtr each();

	/**
	* @brief iterator
	*/
	void assign(const AnyPtr& iterator);

	void concat(const AnyPtr& iterator);

	AnyPtr* data(){
		return values_;
	}

public:

	class iterator{
	public:
		
		iterator(AnyPtr* p = 0)
			:p_(p){}
		
		AnyPtr& operator *() const{
			return *p_;
		}

		AnyPtr* operator ->() const{
			return p_;
		}

		iterator& operator ++(){
			++p_;
			return *this;
		}

		iterator operator ++(int){
			iterator temp(*this);
			++p_;
			return *this;
		}

		friend bool operator ==(iterator a, iterator b){
			return a.p_ == b.p_;
		}

		friend bool operator !=(iterator a, iterator b){
			return a.p_ != b.p_;
		}

	private:
		AnyPtr* p_;
	};

	iterator begin(){
		return iterator(values_);
	}

	iterator end(){
		return iterator(values_ + size_);
	}


protected:

	int_t calc_offset(int_t i);
	void throw_index_error();

	AnyPtr* values_;
	uint_t size_;
	uint_t capa_;

	virtual void visit_members(Visitor& m);
};

class MultiValue : public Array{
public:

	MultiValue(int_t size = 0)
		:Array(size){}

	MultiValuePtr clone();

	MultiValuePtr flatten_mv();

	MultiValuePtr flatten_all_mv();

	StringPtr to_s();

};

inline MultiValuePtr mv(){
	return xnew<MultiValue>();
}

inline MultiValuePtr mv(const AnyPtr& v){
	MultiValuePtr ret = xnew<MultiValue>();
	ret->push_back(v);
	return ret;
}

inline MultiValuePtr mv(const AnyPtr& v1, const AnyPtr& v2){
	MultiValuePtr ret = xnew<MultiValue>();
	ret->push_back(v1);
	ret->push_back(v2);
	return ret;
}

}
