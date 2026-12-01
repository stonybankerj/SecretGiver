//============================================================================
// Name        : SecretGiver.cpp
// Author      : John Klippenstein
// Version     :
// Copyright   : Your copyright notice
// Description : Uses schema2cpp to load givers and receivers from JSON
//============================================================================

#include <iostream>
#include <algorithm>
#include <iterator>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include <fstream>
#include <filesystem>
#include <random>
#include <chrono>
#include <functional>

#include "InputConfig.hpp"
#include "Giver.hpp"

using namespace std;


std::function<size_t(size_t)> getRandomFunction(
	unsigned seed = static_cast<unsigned>(chrono::system_clock::now().time_since_epoch().count()))
{
	minstd_rand0 generator(seed);
	return [generator](const size_t max) mutable
	{
		std::uniform_int_distribution<size_t> distribution(0, max);
		return distribution(generator);
	};
}

bool AssignRecipients(vector<Giver>& givers, const set<string>& recipients, const std::function<size_t(size_t)>& randomFunction)
{
	set<string> remainingRecipients = recipients;
	for(auto& nextGiver : givers)
	{
		if(auto assignedRecipient = nextGiver.AssignRecipient(remainingRecipients, randomFunction))
		{
			remainingRecipients.erase(*assignedRecipient);
		}
		else
		{
			return false;
		}
	}
	return true;
}

pair<vector<Giver>, const set<string>> parseConfig(const InputConfig& config)
{
	vector<Giver> givers;
	for (const auto& g : config.givers)
	{
		set excludes(g.excludes.begin(), g.excludes.end());
		givers.emplace_back(g.name, excludes);
	}

	const set<string> recipients {config.recipients.begin(), config.recipients.end()};
	return {givers, recipients};
}

void assignAllRecipients(vector<Giver>& givers, const set<string>& recipients, const std::function<size_t(size_t)>& randomFunction) {
	bool allAssigned = false;
	while(!allAssigned)
	{
		allAssigned = AssignRecipients(givers, recipients, randomFunction);
	}
}

int main() {
	const filesystem::path outputDirectory("givers");

	// Load givers and receivers from the embedded schema2cpp-generated data
	const InputConfig& config = defaultInputConfig();
	auto [givers, recipients] = parseConfig(config);
	const std::function<size_t(size_t)> randomFunction = getRandomFunction();

	assignAllRecipients(givers, recipients, randomFunction);

	// now create a bunch of files, name is giver, contents is recipient
	for(const auto & nextGiver : givers)
	{
		nextGiver.Write(outputDirectory);
	}

	return 0;
}
