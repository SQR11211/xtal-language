#include "xtal.h"
#include "xtal_macro.h"

namespace xtal{

namespace{
	MapPtr user_text_map_;

	void uninitialize_text(){
		user_text_map_ = null;
	}
}

class FormatSpecifier : public Base{
public:

	enum{ BUF_MAX = 20, REAL_BUF_MAX = BUF_MAX + 2 };
	
	char_t buf_[REAL_BUF_MAX];
	char_t type_;
	int_t pos_, width_, precision_;
	
public:

	enum{ FORMAT_SPECIFIER_MAX = 20 };
	
	int_t type();
	int_t max_buffer_size();

	char_t change_int_type();
	char_t change_float_type();
	
	void make_format_specifier(char_t* dest, char_t type, bool int_type = false);

	const char_t* parse_format(const char_t* str);

private:
	
	const char_t* parse_format_inner(const char_t* str);

};

class Format : public Base{
public:

	Format(const StringPtr& str = "");
	void set(const char_t* str);
	virtual void call(const VMachinePtr& vm);
	void to_s(const VMachinePtr& vm);
	AnyPtr serial_save();
	void serial_load(const StringPtr& v);

private:

	MapPtr values_;
	StringPtr original_;
	bool have_named_;
	
	virtual void visit_members(Visitor& m){
		Base::visit_members(m);
		m & values_ & original_;
	}
};

class Text : public Base{
public:

	Text(const StringPtr& key = "");
	virtual void call(const VMachinePtr& vm);
	void to_s(const VMachinePtr& vm);
	AnyPtr serial_save();
	void serial_load(const StringPtr& v);

private:	
	StringPtr key_;
};


void set_text_map(const MapPtr& map){
	user_text_map_ = map;
}

void append_text_map(const MapPtr& map){
	user_text_map_ = user_text_map_->cat(map);
}

MapPtr get_text_map(){
	return user_text_map_;
}

AnyPtr text(const StringPtr& text){
	return xnew<Text>(text);
}

AnyPtr format(const StringPtr& text){
	return xnew<Format>(text);
}


char_t FormatSpecifier::change_int_type(){
	switch(type_){
	case 'i': case 'd': case 'x': case 'X':
		return type_;
		break;
	
	default:
		return 'i';
		break;
	}
}

char_t FormatSpecifier::change_float_type(){
	switch(type_){
	case 'e': case 'E': case 'g':
	case 'G': case 'f':
		return type_;
		break;
	
	default:
		return 'g';
		break;
	}
}
	
int_t FormatSpecifier::type(){
	return type_;
}

int_t FormatSpecifier::max_buffer_size(){
	return width_ + precision_;
}

void FormatSpecifier::make_format_specifier(char_t* dest, char_t type, bool int_type){
	*dest++ = '%';

	{ // 
		const char_t* src = buf_;
		while(*dest++ = *src++){}
		--dest;
	}

	if(int_type){ // int_t 64-bit
		const char_t* src = XTAL_INT_FMT;
		while(*dest++ = *src++){}
		--dest;
	}

	*dest++ = type;
	*dest++ = 0;
}

const char_t* FormatSpecifier::parse_format(const char_t* str){
	width_ = 0;
	precision_ = 0;
	pos_ = 0;		
	str = parse_format_inner(str);
	if(*str) type_ = *str++;
	buf_[pos_] = '\0';
	return str;
}

const char_t* FormatSpecifier::parse_format_inner(const char_t* str){

	while(str[0]){
		switch(str[0]){
		case '-': case '+': case '0': case ' ': case '#':
			buf_[pos_++] = *str++;
			if(pos_ == BUF_MAX){
				return str;
			}
			continue;
		}
		break;
	}
	
	width_ = 0;
	while(str[0]){
		if(str[0]>='0' && str[0]<= '9'){
			width_ *= 10;
			width_ += str[0]-'0';
			buf_[pos_++] = *str++; 
			if(pos_ == BUF_MAX){
				return str;
			}
		}
		else{
			break;
		}
	}

	if(str[0]=='.'){	
		buf_[pos_++] = *str++; 
		if(pos_ == BUF_MAX){
			return str;
		}
		
		precision_ = 0;
		while(str[0]){
			if(str[0]>='0' && str[0]<= '9'){
				precision_ *= 10;
				precision_ += str[0]-'0';
				buf_[pos_++] = *str++; 
				if(pos_ == BUF_MAX){
					return str;
				}
			}
			else{
				break;
			}
		}
	}

	return str;
}

Format::Format(const StringPtr& str){
	set(str->c_str());
}

void Format::set(const char_t* str){

	values_ = xnew<Map>();
	original_ = xnew<String>(str);
	have_named_ = false;

	const char_t* begin = str;
	char_t buf[256];
	int_t bufpos = 0, n = 0;
	while(true){
		if(str[0]=='%'){
			values_->set_at((int_t)values_->size(), xnew<String>(begin, str));
			str++;
			
			if(str[0]=='%'){
				begin = str++;
			}
			else{
				if(str[0]=='('){
					str++;
					bufpos = 0;
					
					if(!test_digit(str[0])){
						have_named_ = true;
					}

					while(str[0]!=0 && str[0]!=')' && bufpos!=255){
						buf[bufpos++] = str[0];
						str++;					
					}

					if(str[0]==')'){
						str++;
					}

					buf[bufpos++] = 0;
				}
				else{
					bufpos = XTAL_SPRINTF(buf, 256-bufpos, XTAL_STRING("%d"), (u32)n++);
				}

				SmartPtr<FormatSpecifier> ret = xnew<FormatSpecifier>();
				str = ret->parse_format(str);
				values_->set_at(buf, ret);
				begin = str;
			}
		}
		else if(str[0]=='\0'){
			values_->set_at((int_t)values_->size(), xnew<String>(begin, str));
			break;
		}
		else{
			str++;
		}
	}
}

void Format::call(const VMachinePtr& vm){

	if(!have_named_){
		vm->flatten_arg();
	}

	string_t buf;
	char_t cbuf[256];
	char_t spec[FormatSpecifier::FORMAT_SPECIFIER_MAX];
	char_t* pcbuf;
	
	Xfor2(k, v, values_){
		if(type(k)==TYPE_INT){
			buf += v->to_s()->c_str();
		}
		else{
			AnyPtr a = vm->arg(k->to_s()->intern());
			if(!a){
				a = vm->arg(k->to_i());
			}
			
			SmartPtr<FormatSpecifier> fs = xnew<FormatSpecifier>(*ptr_cast<FormatSpecifier>(v));
			size_t malloc_size = 0;
			if(fs->max_buffer_size()>=256){
				malloc_size = fs->max_buffer_size() + 1;
				pcbuf = (char_t*)user_malloc(malloc_size);
			}
			else{
				pcbuf = cbuf;
			}
			
			switch(type(a)){
				XTAL_DEFAULT{
					StringPtr str = a->to_s();
					
					if(str->buffer_size()>=256){
						if(str->buffer_size()>malloc_size){
							if(malloc_size!=0){
								user_free(pcbuf);
							}
							
							malloc_size = str->buffer_size() + fs->max_buffer_size() + 1;
							pcbuf = (char_t*)user_malloc(malloc_size);
						}
					}
					fs->make_format_specifier(spec, 's');
					XTAL_SPRINTF(pcbuf, malloc_size ? malloc_size : 255, spec, str->c_str());
					buf += pcbuf;
				}

				XTAL_CASE(TYPE_NULL){
					buf += XTAL_STRING("<null>");
				}

				XTAL_CASE(TYPE_INT){
					fs->make_format_specifier(spec, fs->change_int_type(), true);
					XTAL_SPRINTF(pcbuf, malloc_size ? malloc_size : 255, spec, ivalue(a));
					buf += pcbuf;
				}
				
				XTAL_CASE(TYPE_FLOAT){
					fs->make_format_specifier(spec, fs->change_float_type());
					XTAL_SPRINTF(pcbuf, malloc_size ? malloc_size : 255, spec, (double)fvalue(a));
					buf += pcbuf;
				}
			}
			
			if(malloc_size!=0){
				user_free(pcbuf);
			}
		}
	}

	vm->return_result(xnew<String>(buf));
}

void Format::to_s(const VMachinePtr& vm){
	call(vm);
}

AnyPtr Format::serial_save(){
	return original_;
}

void Format::serial_load(const StringPtr& v){
	set(v->c_str());
}

Text::Text(const StringPtr& key)
	:key_(key){}

void Text::call(const VMachinePtr& vm){
	if(user_text_map_){
		if(const AnyPtr& value=user_text_map_->at(key_)){
			xnew<Format>(value->to_s())->call(vm);
			return;
		}
	}
	
	vm->return_result(key_);
}

void Text::to_s(const VMachinePtr& vm){
	call(vm);
}

AnyPtr Text::serial_save(){
	return key_;
}

void Text::serial_load(const StringPtr& v){
	key_ = v;
}


///////////////////////////////////////////////////////////////

void initialize_text(){
	register_uninitializer(&uninitialize_text);
	user_text_map_ = xnew<Map>();

	{
		ClassPtr p = new_cpp_class<Format>("Format");
		p->method("to_s", &Format::to_s);
		p->method("serial_save", &Format::serial_save);
		p->method("serial_load", &Format::serial_load);
		p->def("serial_new", ctor<Format>());
	}

	{
		ClassPtr p = new_cpp_class<Text>("Text");
		p->method("to_s", &Text::to_s);
		p->method("serial_save", &Text::serial_save);
		p->method("serial_load", &Text::serial_load);
		p->def("serial_new", ctor<Text>());
	}

	builtin()->def("Format", get_cpp_class<Format>());
	builtin()->def("Text", get_cpp_class<Text>());


	MapPtr tm = xnew<Map>();
	
	tm->set_at(XTAL_STRING("Xtal Compile Error 1001"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1002"), XTAL_STRING(" '%(char)s' "));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1003"), XTAL_STRING("';' "));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1004"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1005"), XTAL_STRING(""));

	tm->set_at(XTAL_STRING("Xtal Compile Error 1006"), XTAL_STRING("breakcontinue"));

	tm->set_at(XTAL_STRING("Xtal Compile Error 1008"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1009"), XTAL_STRING(" '%(name)s'  "));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1010"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1011"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1012"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1013"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1014"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1015"), XTAL_STRING("%(n)d"));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1016"), XTAL_STRING("assert"));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1017"), XTAL_STRING("%%"));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1018"), XTAL_STRING("default"));
	
	tm->set_at(XTAL_STRING("Xtal Compile Error 1019"), XTAL_STRING("'%(name)s'"));

	tm->set_at(XTAL_STRING("Xtal Compile Error 1021"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1022"), XTAL_STRING("255"));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1023"), XTAL_STRING(" '%(name)s' "));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1024"), XTAL_STRING(" '%(name)s' "));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1025"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1026"), XTAL_STRING(" '%(name)s' "));
	tm->set_at(XTAL_STRING("Xtal Compile Error 1027"), XTAL_STRING(""));
	
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1001"), XTAL_STRING("%(object)s  '%(no)s'"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1002"), XTAL_STRING("eval"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1003"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1004"), XTAL_STRING(" '%(required)s''%(type)s'"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1005"), XTAL_STRING("'%(object)s' %(min)s%(value)s"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1006"), XTAL_STRING("'%(object)s' %(min)s%(max)s%(value)s"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1007"), XTAL_STRING("'%(object)s' %(value)s"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1008"), XTAL_STRING("'%(object)s'"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1009"), XTAL_STRING("Xtal"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1010"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1011"), XTAL_STRING("%(object)s"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1012"), XTAL_STRING("yieldfiber"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1013"), XTAL_STRING("%(object)s :: new "));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1014"), XTAL_STRING(" '%(name)s' "));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1015"), XTAL_STRING("%(object)s "));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1016"), XTAL_STRING(" '%(name)s' "));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1017"), XTAL_STRING("%(object)s  %(accessibility)s "));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1018"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1019"), XTAL_STRING("C++"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1020"), XTAL_STRING(""));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1021"), XTAL_STRING("%(object)s '%(pick)s'"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1023"), XTAL_STRING("1"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1024"), XTAL_STRING("0"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1025"), XTAL_STRING("ChRange"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1026"), XTAL_STRING("Xeg"));
	tm->set_at(XTAL_STRING("Xtal Runtime Error 1027"), XTAL_STRING("Xeg"));

	append_text_map(tm);
}

}
