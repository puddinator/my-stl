#include <iostream>
#include "UnorderedMap.h"
#include "UnorderedMapProbing.h"
#include "UnorderedMapList.h"
#include "Vector.h"

int main() {
//	std::cout << "Hello, World!" << std::endl;
	james::UnorderedMap<int, int> unorderedMap;
	std::cout << "does it contain key 4: " << unorderedMap.contains(4) << std::endl;
	unorderedMap.try_emplace(4, 1);
	std::cout << "does it contain key 4: " << unorderedMap.contains(4) << std::endl;
	std::cout << "value at key 4: " << unorderedMap[4] << std::endl;

	james::UnorderedMapList<int, int> unorderedMap1;
	std::cout << "does it contain key 4: " << unorderedMap1.contains(4) << std::endl;
	unorderedMap1.try_emplace(4, 1);
	std::cout << "does it contain key 4: " << unorderedMap1.contains(4) << std::endl;
	std::cout << "value at key 4: " << unorderedMap1[4] << std::endl;

	james::UnorderedMapProbing<int, int> unorderedMap2;
	std::cout << "does it contain key 4: " << unorderedMap2.contains(4) << std::endl;
//	unorderedMap2.try_emplace(4, 1);
	std::cout << "does it contain key 4: " << unorderedMap2.contains(4) << std::endl;
	std::cout << "value at key 4: " << unorderedMap2[4] << std::endl;

//	james::Vector<std::string> vector;
//	std::cout << "vector size: " << vector.getSize() << std::endl;
//	vector.push_back("hi");
//	vector.push_back("hi");
//	std::cout << "vector size: " << vector.getSize() << std::endl;
//	vector.pop_back();
//	std::cout << "vector size: " << vector.getSize() << std::endl;
	return 0;
}
