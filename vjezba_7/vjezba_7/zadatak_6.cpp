#include<iostream>
#include<fstream>
#include<string>
#include<map>
#include<vector>
#include<algorithm>
#include<cctype>

std::string clean(const std::string& word)
{
	std::string result;

	for (char c : word)
	{
		unsigned char ch = static_cast<unsigned char>(c);

		if (std::isalpha(ch))
		{
			result += static_cast<char>(std::tolower(ch));
		}
	}
	return result;
}
struct WordCount
{
	std::string word;
	int count;
};

int main()
{
	std::ifstream file("tekst.txt");

	if (!file)
	{
		std::cout << "Greska pri otvaranju datoteke" << std::endl;
		return 1;
	}
	std::map<std::string, int> freq;
	std::string word;

	while (file >> word)
	{
		std::string w = clean(word);

		if (!w.empty())
		{
			++freq[w];
		}
	}
	file.close();

	std::cout << "razlicitih rijeci: " << freq.size() << std::endl;

	std::cout << "alice: " << freq["alice"] << std::endl;

	std::vector<WordCount>words;

	for (const auto& p : freq)
	{
		words.push_back({ p.first, p.second });
	}

	std::sort(words.begin(), words.end(), [](const WordCount& a, const WordCount& b)
		{
			if (a.count != b.count)
				return a.count > b.count;
			return a.word < b.word;
		});
	
	for (int i = 0; i < 5 && i < words.size(); ++i)
	{
		std::cout << words[i].word << ": " << words[i].count << std::endl;
	}

	return 0;
}
