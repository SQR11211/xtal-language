
#pragma once

namespace xtal{
	
/**
* @brief 
*
* 
* -222
*/
int_t ch_len(char_t lead);

/**
* @brief 
*
* int_t ch_len(char_t lead)
* ch_len-2str2
*/
int_t ch_len2(const char_t* str);


/**
* @brief 
*
*  a b 
*/
StringPtr ch_inc(const char_t* data, int_t buffer_size);

/**
* @brief 
*
*  a b
* 0 
*  ba
*/
int_t ch_cmp(const char_t* a, uint_t asize, const char_t* b, uint_t bsize);

uint_t edit_distance(const void* data1, uint_t size1, const void* data2, uint_t size2);

inline bool test_range(int ch, int begin, int end){
	return begin<=ch && ch<=end;
}

inline bool test_digit(int ch){
	return test_range(ch, '0', '9');
}

inline bool test_lalpha(int ch){
	return test_range(ch, 'a', 'z');
}

inline bool test_ualpha(int ch){
	return test_range(ch, 'A', 'Z');
}

inline bool test_alpha(int ch){
	return test_lalpha(ch) || test_ualpha(ch);
}

inline bool test_space(int ch){
	return ch==' ' || ch=='\t' || ch=='\n' || ch=='\r';
}

inline bool test_ident_first(int ch){
	return test_alpha(ch) || ch_len(ch)>1;
}

inline bool test_ident_rest(int ch){
	return test_ident_first(ch) || test_digit(ch) || ch=='_';
}

inline bool test_delim(int ch){
	return ch==';' || ch==':' || ch=='}' || ch==']' || ch==')' || ch==',';
}

void set_code_sjis();
void set_code_euc();
void set_code_utf8();

class CodeLib{
public:
	virtual ~CodeLib(){}
	virtual void initialize(){}
	virtual int_t ch_len(char_t lead) = 0;
	virtual int_t ch_len2(const char_t* str){ return ch_len(*str); }
	virtual StringPtr ch_inc(const char_t* data, int_t buffer_size);
	virtual int_t ch_cmp(const char_t* a, int_t asize, const char_t* b, int_t bsize);
};

void set_code(CodeLib& lib);


struct ChMaker{

	ChMaker(){
		pos = 0;
		len = -1;
	}

	bool is_completed(){
		return pos==len;
	}

	void add(char_t ch);

	IDPtr to_s();

	void clear(){
		pos = 0;
		len = -1;
	}

	int_t pos;
	int_t len;
	char_t buf[8];
};
}
