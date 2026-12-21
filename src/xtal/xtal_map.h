
#pragma once

namespace xtal{

class Map : public Base{
public:

	Map()
		:default_value_(undefined){}
		
	/**
	* @brief i
	*
	*/
	const AnyPtr& at(const AnyPtr& key);
	
	/**
	* @brief i
	*
	*/	
	void set_at(const AnyPtr& key, const AnyPtr& value){
		insert(key, value);
	}

	/**
	* @brief i
	*
	*/	
	void insert(const AnyPtr& akey, const AnyPtr& value){
		const AnyPtr& key = calc_key(akey);
		table_.insert(key, value);
	}

	/**
	* @brief key
	*
	*/
	void erase(const AnyPtr& akey){
		const AnyPtr& key = calc_key(akey);
		table_.erase(key);
	}

	/**
	* @brief 
	*
	*/
	int_t size(){
		return table_.size();
	}
	
	/**
	* @brief 
	*
	*/
	int_t length(){
		return table_.size();
	}

	/**
	* @brief 
	*
	*/
	bool empty(){
		return table_.empty();
	}

	/**
	* @brief 
	*
	*/
	MapPtr cat(const MapPtr& a);

	/**
	* @brief 
	*
	*/
	MapPtr cat_assign(const MapPtr& a);

	/**
	* @brief 
	*
	*/
	StringPtr to_s();

	/**
	* @brief == 
	*/
	bool op_eq(const MapPtr& other);
		
	/**
	* @brief [key, value]Iterator
	*
	*/
	AnyPtr pairs();
	
	/**
	* @brief keyIterator
	*
	*/
	AnyPtr keys();
	
	/**
	* @brief valueIterator
	*
	*/
	AnyPtr values();

	/**
	* @brief [key, value]Iterator
	*
	* pairs
	*/
	AnyPtr each(){
		return pairs();
	}
	
	/**
	* @brief 
	*
	*/
	MapPtr clone();

	/**
	* @brief 
	*
	*/
	void clear(){
		table_.clear();
	}
	
	MapPtr to_m(){
		return from_this(this);
	}

	void push_all(const VMachinePtr& vm);

	const AnyPtr& default_value(){
		return default_value_;
	}

	void set_default_value(const AnyPtr& default_value){
		default_value_ = default_value;
	}

protected:

	struct Fun{
		static uint_t hash(const AnyPtr& key){
			return (rawvalue(key) ^ type(key) ^ (rawvalue(key)>>3));
		}

		static bool eq(const AnyPtr& a, const AnyPtr& b){
			return raweq(a, b);
		}
	};

	typedef Hashtable<AnyPtr, AnyPtr, Fun> table_t;

	const AnyPtr& calc_key(const AnyPtr& key);

public:

	typedef table_t::iterator iterator;

	iterator begin(){
		return table_.begin();
	}

	iterator end(){
		return table_.end();
	}
	
protected:

	table_t table_;
	AnyPtr default_value_;

	virtual void visit_members(Visitor& m);
};


class Set : public Map{
public:

	/**
	* @brief valuekeyIterator
	*
	*/
	AnyPtr each();
};

}//namespace

