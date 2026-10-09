#pragma once

#include <string>


class Section
{
public:
	Section(std::string name);
	Section(Section&) = delete;
	Section(Section&&) = delete;
	Section& operator=(Section&) = delete;
	Section& operator=(Section&&) = delete;
	~Section() = default;

	[[nodiscard]] const std::string& getName() const { return m_name; }
	void setName(const std::string& name) { m_name = name; }

private:
	std::string m_name;
};

