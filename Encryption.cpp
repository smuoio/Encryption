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
	std::string hash;
	// calcolo hash
	std::string newhash;
	const EVP_MD *md = nullptr;
	md = EVP_md5();
	sign::getInstance().checkhash(hash, md, newhash);

return 0;
}

