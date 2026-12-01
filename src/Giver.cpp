

#include "Giver.hpp"

set<string> extendSet(set<string> original, const string& extension)
{
	original.insert(extension);
	return original;
}


	Giver::Giver(string  name, const set<string>& excludeList) :
	m_name(std::move(name)), m_excludeList(extendSet(excludeList, m_name))
	{
	}


	optional<string> Giver:: AssignRecipient(
		const set<string>& unassignedRecipients,
		const std::function<size_t(size_t)>& randomFunction)
	{
		const vector availableRecipients(AvailableRecipients(unassignedRecipients));
		if(availableRecipients.empty())
		{
			std::cout << "Failed to find recipient for" << m_name;
			return nullopt;
		}

		const auto randomIndex = randomFunction(availableRecipients.size()-1);
		m_recipient = availableRecipients[randomIndex];

		return m_recipient;
	}

	void Giver::Write(const filesystem::path& outputDirectory) const
	{
		try
		{
			create_directory(outputDirectory);
			ofstream output(outputDirectory / m_name);
			output << m_recipient;
			output.close();
		}
		catch(const filesystem::filesystem_error& exception)
		{
			cout << "Creating " << outputDirectory << " failed. Error: " << exception.what() << endl;
		}

	}

	[[nodiscard]] vector<string> Giver::AvailableRecipients(const set<string>& unassignedRecipients) const
	{
		vector<string> difference_set(unassignedRecipients.size());
		const auto it = set_difference(unassignedRecipients.begin(), unassignedRecipients.end(),
						m_excludeList.begin(), 	m_excludeList.end(), difference_set.begin());
		difference_set.resize(it - difference_set.begin());
		return difference_set;
	}


