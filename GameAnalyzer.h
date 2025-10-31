#pragma once
#include <cstdlib>
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <cpr/cpr.h>
#include <unordered_map>

using std::string;
using nlohmann::json;

class GameAnalyzer
{
	public:
		string getAnalysis(const string& filePath);
		void saveAnalyzedFile(const string& filePath, const string& aiResponse);
	
	private:
		string readFileToString(const string& filePath);
		std::unordered_map<std::string, std::string> loadEnvFile(const std::string& filePath);
};