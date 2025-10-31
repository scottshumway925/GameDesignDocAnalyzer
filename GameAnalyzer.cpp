#include "GameAnalyzer.h"

string GameAnalyzer::getAnalysis(const string& filePath)
{
	string key;
	std::cout << "\nRetrieving AI analysis. Please wait." << std::endl << std::endl;
	try {
		auto env = loadEnvFile("keys.env");
		if (env.find("OPENROUTER_ANALYZER_KEY") == env.end()) {
			throw std::runtime_error("OPENROUTER_ANALYZER_KEY not found in .env");
		}

		key = env["OPENROUTER_ANALYZER_KEY"];
	}
	catch (const std::exception& e) {
		return "Error loading .env";
	}

	string base_url = "https://openrouter.ai/api/v1/chat/completions";
	string file = readFileToString(filePath);

	json body = {
		{"model", "google/gemini-2.0-flash-exp:free"},
		{"messages", json::array({
			{
				{"role", "user"},
				{"content", json::array({
					{
						{"type", "text"},
						{"text", "You are a game designer. Please analyze this game design document. I would like multiple sections in regards to your analysis. 1 - What are the strengths of the project. 2 - What are the weaknesses of the project. 3 - What are the market considerations of the project. 4 - What are the recommendations you would make to help ensure the success of this game:\n\n" + file}
					}
				})}
			}
		})}
	};

	cpr::Response response = cpr::Post(
		cpr::Url{ base_url },
		cpr::Header{
			{"Content-Type", "application/json"},
			{"Authorization", "Bearer " + key},
		},
		cpr::Body{ body.dump() }
		);

	if (response.status_code != 200)
	{
		throw std::runtime_error("Requests failed. Code: " + std::to_string(response.status_code) + "\nResponse: " + response.text);
	}

	json result = json::parse(response.text);
	if (result.contains("choices") && result["choices"][0].contains("message")) 
	{
		return result["choices"][0]["message"]["content"];
	}
	else
	{
		throw std::runtime_error("Unexpected API response: " + result.dump(4));
	}
}

string GameAnalyzer::readFileToString(const string& filePath)
{
	// reading file
	std::ifstream fin(filePath);
	if (!fin.is_open())
	{
		throw std::runtime_error("Could not open file: " + filePath);
	}

	std::ostringstream buffer;
	buffer << fin.rdbuf();
	return buffer.str();
}

std::unordered_map<std::string, std::string> GameAnalyzer::loadEnvFile(const std::string& filePath) {
	std::unordered_map<std::string, std::string> envVars;
	std::ifstream file(filePath);
	if (!file.is_open()) {
		throw std::runtime_error("Could not open .env file: " + filePath);
	}

	std::string line;
	while (std::getline(file, line)) {
		// Ignore empty lines or comments
		if (line.empty() || line[0] == '#') continue;

		std::size_t eqPos = line.find('=');
		if (eqPos == std::string::npos) continue;

		std::string key = line.substr(0, eqPos);
		std::string value = line.substr(eqPos + 1);

		envVars[key] = value;
	}

	return envVars;
}

void GameAnalyzer::saveAnalyzedFile(const string& filePath, const string& aiResponse)
{
	char userResponse = 'm';
	while (userResponse != 'y' && userResponse != 'n')
	{
		std::cout << "Would you like to save your response to a file (y/n): ";
		std::cin >> userResponse;

		if (userResponse == 'y')
		{
			string analyzedFilePath = "analyzed-" + filePath;
			std::ofstream fout(analyzedFilePath);
			if (!fout.is_open())
			{
				std::cout << "Error in opening file. Your response has not been saved.";
				return;
			}

			fout << aiResponse;

			fout.close();

			std::cout << "File save to " << analyzedFilePath << "\n"  << std::endl;
		}
		else if (userResponse != 'n')
		{
			std::cout << "That was not a valid option. Please enter a valid input." << std::endl;
		}
	}
	

}