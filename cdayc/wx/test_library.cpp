#include <wx/wx.h>
#include <cassert>
#include <sstream>
#include "library.h"

int main()
{
	Library lib;
	std::istringstream records(
	    "S0101    Corphan\n"
	    "S01011999 First\r\n"
	    "S01011999Csecond part\r\n"
	    "S01011999Cthird part\n"
	    "Xcategory=music\n"
	    "B02292023 Invalid\n"
	    "S0101\n"
	    "R010108   Partial range\n"
	    "R010109317Invalid end\n"
	    "R080909107Only Sundays\n"
	    "S0809    2Only Tuesdays\n"
	    "B0101  70 Last");
	lib.ReadStream(records);
	assert(lib.GetCount() == 4);
	assert(lib.GetFirst()->GetData()->description == "First second part third part");
	assert(lib.GetLast()->GetData()->year == 70);
	assert(lib.GetLast()->GetData()->category == "music");
	assert(lib.Show(EVENT_REMINDER, 8, 9, 0).Contains("Only Sundays"));
	assert(lib.Show(EVENT_REMINDER, 8, 9, 1).empty());
	assert(lib.Show(EVENT_GENERAL, 8, 9, 2).Contains("Only Tuesdays"));
	assert(lib.Show(EVENT_GENERAL, 8, 9, 0).empty());

	std::istringstream long_line("S01012000 " + std::string(15000, 'a') + "\n");
	lib.ReadStream(long_line);
	assert(lib.GetCount() == 5);
	assert(lib.GetLast()->GetData()->description.size() == 15000);
}
