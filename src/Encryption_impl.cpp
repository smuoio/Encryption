/**
 * @file Encryption.cpp
 * @brief implementation of class sign
 * @author Salvatore Muoio
 */
#include <filesystem>
#include <vector>
#include "Encryption.hpp"

namespace fs = std::filesystem;
_sign::t_sign_data sign_data;

std::ifstream sign::findfile(const std::string& extension)
{
	fs::path folder = ".";
	//std::ifstream file("");
	for(const auto&entry : fs::directory_iterator(folder))
	{
		if(entry.path().extension() == extension)
		{
			std::ifstream file(entry.path());
			std::cout<<"findfile::entry.patch()"<<entry.path()<<std::endl;
			if(!file){
				std::cerr<<"Error to open the file"<<std::endl;
				continue;
			}
			return(file);
		}//if
	}//for
	return std::ifstream{};
}


bool sign::readhash(std::string& hash)
{
	bool lret = false;
	std::string extension = ".md5";
	//fs::path folder = ".";
	auto file = findfile(extension);
	if(!file.is_open())
		std::cerr<<"Error file"<<std::endl;
	else{
		std::string line;
		file>>hash;
		std::cout<<line<<std::endl;
		lret = true;
		file.close();
	}
	return(lret);
}

void sign::checkhash(std::string& hash, const EVP_MD *md, std::string& newhash, const char* extension)
{
	//
	//std::string tmphash;
	if (this->readhash(hash))
		std::cout << "hash = "<<hash<<std::endl;
	//std::cout<<"hash by file ="<<shash<<std::endl;
	//find file to upload
	//const std::string extension = ".txt";
	std::cout<<extension<<std::endl;
	auto file = findfile(extension);

	//std::ifstream file ("example.txt", std::ios::binary);
	if(!file.is_open())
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
	std::cout<<"newhash = "<<newhash<<std::endl;
	if(this->comparehashes(hash,newhash))
		std::cout<<"equal hashes "<<std::endl;
	else
		std::cout<<"not equal hashes "<<std::endl;
}

bool sign::comparehashes(const std::string hash_customer, const std::string hash_computed)
{

	int result = hash_customer.compare(hash_computed);

	return(( result == 0) ? true : false);

}
