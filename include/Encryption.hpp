/**
 * @file Encryption.hpp
 * @brief file description of sign class
 * @author Salvatore Muoio
 */

#ifndef __ENCRYPTION_HPP__
#define __ENCRYPTION_HPP__

#include <openssl/evp.h>
#include <fstream>
#include <iostream>

namespace _sign
{
	typedef struct
	{
		std::string hash;
		std::string newhash;
		std::string extension;
	}t_sign_data;
};
extern _sign::t_sign_data sign_data;


// singleton class!!!!
class sign
{
private:
	sign() = default;
	~sign() = default;
	bool readhash(std::string& hash);
	std::ifstream findfile(const std::string& extension);
	bool comparehashes(const std::string hash_customer, const std::string hash_computed);
public:
	static sign& getInstance(){
		static sign instance;
		std::cout<<" get instance "<<std::endl;
		return instance;
	}
	void checkhash(std::string& hash, const EVP_MD *md, std::string& newhash, const char* extension);

};


#endif
