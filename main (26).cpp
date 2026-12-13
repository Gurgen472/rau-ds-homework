#include <iostream>
#include <vector>
#include <set>
#include <cstdlib>
#include <cmath>
std::vector<int> findMissingNumbers(const std::vector<int>& nums, int N) {
	std::set<int> s;

	for(int i = 0; i < nums.size(); ++i) {
		s.insert(nums[i]);
	}
	std::vector<int> result;

	for(int i = 1; i <= N; ++i) {
		if(s.find(i) == s.end()) {
			result.push_back(i);
		}
	}

	return result;
}
int findClosest(const std::set<int>& s,int k) {
	if(s.empty()) {
		return -1;
	}
	auto it=s.lower_bound(k);
	if(it==s.begin()) {
		return *it;
	}
	if(it==s.end()) {
		--it;
		return *it;
	}
	int right=*it;
	--it;
	int left=*it;
	int a=abs(k-left);
	int b=abs(k-right);
	if(a<=b) {
		return left;
	} else {
		return right;
	}
}
int rangeCount(std::set<int>& s,int low,int high) {
	if(low>high) {
		return 0;
	}
	auto left=s.lower_bound(low);
	auto right=s.upper_bound(high);

	int count=0;
	while(left!=right) {
		++count;
		++left;
	}
	return count;
}
std::vector<int> symmetricDifference(const std::vector<int>& arr1,const std::vector<int>& arr2) {
	std::set<int> s1(arr1.begin(), arr1.end());
	std::set<int> s2(arr2.begin(), arr2.end());
	std::set<int> result;

	for(auto it=s1.begin(); it!=s1.end(); ++it) {
		if(s2.count(*it)==0) {
			result.insert(*it);
		}
	}
	for(auto it=s2.begin(); it!=s2.end(); ++it) {
		if(s1.count(*it)==0) {
			result.insert(*it);
		}
	}

	return std::vector<int>(result.begin(),result.end());

}
std::vector<int> removeDuplicates(std::vector<int>& nums) {
	std::set<int> s;
	std::vector<int> result;
	for(int i=0; i<nums.size(); ++i) {
		s.insert(nums[i]);
	}
	for(auto it=s.begin(); it!=s.end(); ++it) {
		result.push_back(*it);
	}
	return result;
}
std::vector<int> findIntersection(const std::vector<int>& arr1,const std::vector<int>& arr2) {
	std::set<int> s1;
	std::set<int> s2;
	std::vector<int> result;

	for (int i = 0; i < arr1.size(); ++i) {
		s1.insert(arr1[i]);
	}

	for (int i = 0; i < arr2.size(); ++i) {
		s2.insert(arr2[i]);
	}

	for (auto it = s2.begin(); it != s2.end(); ++it) {
		if (s1.count(*it) == 1) {
			result.push_back(*it);
		}
	}

	return result;
}
bool isSubset(const std::vector<int>& subset,const std::vector<int>& superset) {
	std::set<int> s1(subset.begin(),subset.end());
	std::set<int> s2(superset.begin(),superset.end());
	for(auto it=s1.begin(); it!=s1.end(); ++it) {
		if(s2.count(*it)==0) {
			return false;
		}
	}
	return true;
}
int removeRange(std::set<int>& s,int low,int high) {
	int count=0;
	for(auto it=s.begin(); it!=s.end();) {
		if(*it>=low && *it<=high) {
			it=s.erase(it);
			count++;
		} else {
			it++;
		}
	}
	return count;
}
bool hasAllCodes(const std::string& s, int k) {
	if (k < 0 || k > s.size()) {
		return false;
	}

	std::set<std::string> result;

	for (int i = 0; i <= s.size() - k; ++i) {
		result.insert(s.substr(i, k));
	}

	return result.size() == pow(2, k);
}
int main()
{
	/* std::vector<int> nums = {1, 3, 5, 6};

	 std::vector<int> result = findMissingNumbers(nums, 6);

	 for(int i = 0; i < result.size(); ++i) {
	     std::cout << result[i] << " ";
	 }
	std::set<int> s = {1, 5, 10, 15, 20};
	std::cout << findClosest(s, 12) << '\n';  // 10
	std::cout << findClosest(s, 13) << '\n';   // 15

	std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
	std::cout << rangeCount(s, 5, 11) << '\n';  // 4 (элементы: 5, 7, 9, 11)

	std::vector<int> arr1 = {1, 2, 3, 4};
	std::vector<int> arr2 = {3, 4, 5, 6};
	auto result = symmetricDifference(arr1, arr2);
	 for(int i = 0; i < result.size(); ++i) {
	    std::cout << result[i] << " ";
	}

	std::vector<int> nums = {4, 2, 5, 2, 3, 4, 1};
	auto result = removeDuplicates(nums);
	for(int i=0;i<result.size();++i){
	    std::cout<<result[i]<<" ";
	}
	std::vector<int> arr1 = {1, 2, 3, 4, 5};
	std::vector<int> arr2 = {3, 4, 5, 6, 7};
	auto result = findIntersection(arr1, arr2);
	for(int i=0; i<result.size(); ++i) {
		std::cout<<result[i]<<" ";
	}
	// result: {3, 4, 5}

	std::vector<int> subset = {1, 3, 5};
	std::vector<int> superset = {1, 2, 3, 4, 5};
	std::cout << isSubset(subset, superset) << '\n';  // 1 (true)

	std::vector<int> subset2 = {1, 6};
	std::cout << isSubset(subset2, superset) << '\n';  // 0 (false)
	
	std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
	int removed = removeRange(s, 5, 11);
	std::cout << removed << '\n';  // 4
	// s теперь содержит: {1, 3, 13, 15}
		*/
	
	std::cout << hasAllCodes("00110110", 2) << '\n';  // 1 (true)
	// Двоичные коды длины 2: "00", "01", "10", "11"
	// Все найдены: "00" (индекс 0), "01" (индекс 1), "11" (индекс 5), "10" (индекс 3)

	std::cout << hasAllCodes("0110", 1) << '\n';      // 1 (true)
	// Двоичные коды длины 1: "0" и "1"
	// Оба присутствуют в строке

	std::cout << hasAllCodes("0110", 2) << '\n';      // 0 (false)
	// Двоичные коды длины 2: "00", "01", "10", "11"
	// Отсутствует "00"

	std::cout << hasAllCodes("0000000001011100", 4) << '\n';  // 0 (false)
	// Не все 16 возможных кодов длины 4 присутствуют

	return 0;
}



