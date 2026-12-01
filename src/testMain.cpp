/*
 * testMain.cpp
 *
 *  Created on: Nov 30, 2026
 *      Author: bedad
 */


#include "InputConfig.hpp"
#include "Giver.hpp"

using namespace std;

int main() {

	// Load givers and receivers from the embedded schema2cpp-generated data
	const InputConfig& config = defaultInputConfig();
	auto [givers, recipients] = parseConfig(config);
	const std::function<size_t(size_t)> randomFunction = getRandomFunction(0);

	assignAllRecipients(givers, recipients, randomFunction);

	assert(givers.size() == recipients.size());

	return 0;
}
