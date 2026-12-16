#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <memory>
#include <string>
#include "Encryption.hpp"
#include "config.h"



int main(int argc, char **argv) {
	std::cout << "Hello World" << std::endl;
	std::cout << "Version " << Encryption_VERSION_MAJOR << "." << Encryption_VERSION_MINOR << std::endl;
	std::cout<<argc<<std::endl;
	std::cout<<argv[1]<<std::endl;
	if(argc == 2)
	{
		// calcolo hash
		const EVP_MD *md = nullptr;
		md = EVP_md5();
		sign::getInstance().checkhash(sign_data.hash, md, sign_data.newhash, argv[1]);
	}//if

return 0;
}

