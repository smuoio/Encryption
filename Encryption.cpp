#include <openssl/evp.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "config.h"

// singleton class!!!!
class sign
{
private:
	sign() = default;
	~sign() = default;
public:
	static sign& getInstance(){
		static sign instance;
		std::cout<<" get instance "<<std::endl;
		return instance;
	}
	void readhash(const std::string& hash, const EVP_MD *md, std::string& newhash);
};


int main(int argc, char **argv) {
	std::cout << "Hello World" << std::endl;
	std::cout << "Version " << Encryption_VERSION_MAJOR << "." << Encryption_VERSION_MINOR << std::endl;
	std::string shash = "68b5f38b9e732e1ba9db62ecbc8a468e";
	// calcolo hash
	std::string newhash;
	const EVP_MD *md = nullptr;
	md = EVP_md5();
	sign::getInstance().readhash(shash, md, newhash);

return 0;
}

void sign::readhash(const std::string& shash, const EVP_MD *md, std::string& newhash)
{
	//
	std::cout<<shash<<std::endl;
	std::ifstream file ("example.txt", std::ios::binary);
	if(!file)
		std::cout<<"file doesn't exist !!!"<<std::endl;
	std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)>
	ctx(EVP_MD_CTX_new(), EVP_MD_CTX_free);
	if(!ctx || EVP_DigestInit_ex(ctx.get(), md, nullptr) != 1){
		std::cerr << "Errore: init OpenSSL failed "<<std::endl;
	}
	// hash compute
	std::vector<char> buffer (1<<20);
	while (file) {
		file.read(buffer.data(), buffer.size());
		std::streamsize n = file.gcount();
		if(n>0 &&
		   EVP_DigestUpdate(ctx.get(), buffer.data(), static_cast<size_t>(n)) != 1)
			std::cerr<<"Errore calcolo hash"<<std::endl;
	}
	unsigned char digest[EVP_MAX_MD_SIZE];
	unsigned int len = 0;
	if(EVP_DigestFinal_ex(ctx.get(), digest, &len) != 1)
		std::cerr<<"Error: hash finalisation failed "<<std::endl;
//	std::string outhash;
	newhash.clear();
	char temp[3];
	for (unsigned int i = 0; i < len; ++i){
		std::snprintf(temp, sizeof(temp), "%02x", digest[i]);
		newhash += temp;
	}//for
	std::cout<<newhash<<std::endl;
}
