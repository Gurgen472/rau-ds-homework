#include <iostream>
#include <vector>
#include <set>
#include <cstdlib>
#include <cmath>
#include <map>
#include <string>
int firstUniqueChar(const std::string& s) {
	std::map<char,int> m;
	for(int i=0; i<s.size(); ++i) {
		m[s[i]]++;
	}
	for(int i = 0; i<s.size(); ++i) {
		if(m[s[i]]==1) {
			return i;
		}
	}
	return -1;
}
std::vector<std::vector<std::string>> groupAnagrams(
const std::vector<std::string>& words) {

	std::map<std::string, std::vector<std::string>> m;
	std::vector<std::vector<std::string>> result;

	for (int i = 0; i < words.size(); ++i) {
		std::string key = words[i];

		std::sort(key.begin(), key.end());

		m[key].push_back(words[i]);
	}

	for (auto it = m.begin(); it != m.end(); ++it) {
		result.push_back(it->second);
	}

	return result;
}
std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
	std::map<int, int> m;
	std::vector<std::pair<int, int>> pairs;
	std::vector<int> result;

	for (int i = 0; i < nums.size(); ++i) {
		m[nums[i]]++;
	}

	for (auto it = m.begin(); it != m.end(); ++it) {
		pairs.push_back({it->second, it->first});
	}

	std::sort(pairs.rbegin(), pairs.rend());

	for (int i = 0; i < k && i < pairs.size(); ++i) {
		result.push_back(pairs[i].second);
	}

	return result;
}
bool isIsomorphic(const std::string& s,
                  const std::string& t) {
	if (s.size() != t.size()) {
		return false;
	}

	std::map<char, char> m1;
	std::map<char, char> m2;

	for (int i = 0; i < s.size(); ++i) {

		if (m1.count(s[i]) != 0) {
			if (m1[s[i]] != t[i]) {
				return false;
			}
		}

		if (m2.count(t[i]) != 0) {
			if (m2[t[i]] != s[i]) {
				return false;
			}
		}

		m1[s[i]] = t[i];
		m2[t[i]] = s[i];
	}

	return true;
}
int main()
{	/*
	std::string s = "leetcode";
	std::cout << firstUniqueChar(s) << '\n';  // 0 ('l')
	std::string s2 = "loveleetcode";
	std::cout << firstUniqueChar(s2) << '\n';  // 2 ('v')
	  */
	std::vector<std::string> words = {"eat", "tea", "tan", "ate", "nat", "bat"};
	auto result = groupAnagrams(words);
	// result: [["eat", "tea", "ate"], ["tan", "nat"], ["bat"]]
	std::vector<int> nums = {1, 1, 1, 2, 2, 3};
	auto result = topKFrequent(nums, 2);
	// result: {1, 2}
	std::cout << isIsomorphic("egg", "add") << '\n';     // 1 (true)
	std::cout << isIsomorphic("foo", "bar") << '\n';     // 0 (false)
	std::cout << isIsomorphic("paper", "title") << '\n'; // 1 (true)
	return 0;
}



