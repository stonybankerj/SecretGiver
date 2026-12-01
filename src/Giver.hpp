#ifndef SRC_GIVER_HPP_
#define SRC_GIVER_HPP_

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

using namespace std;

class Giver
{

	const string m_name;
	const set<string> m_excludeList;
	string m_recipient;

	public:
	Giver(string  name, const set<string>& excludeList);

	optional<string> AssignRecipient(
		const set<string>& unassignedRecipients,
		const std::function<size_t(size_t)>& randomFunction);

	void Write(const filesystem::path& outputDirectory) const;

	private:
			[[nodiscard]] vector<string> AvailableRecipients(const set<string>& unassignedRecipients) const;
};


#endif /* SRC_GIVER_HPP_ */
