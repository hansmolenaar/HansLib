#include <gtest/gtest.h>
#include <sstream>

#include "Logging.h"

using namespace Sudoku;

TEST(LoggingTest, ValuesToString)
{
   std::vector<Value> values;
   std::string retval;

   retval = Logging::ValuesToString(values);
   ASSERT_EQ(retval, "{}");

   values.push_back(1);
   retval = Logging::ValuesToString(values);
   ASSERT_EQ(retval, "{1}");

   values.push_back(9);
   retval = Logging::ValuesToString(values);
   ASSERT_EQ(retval, "{1 9}");
}

TEST(LoggingTest, ValuesToStream)
{
   ValueBits values;
   values.set(5);

   std::ostringstream str;
   str << values;
   ASSERT_EQ(str.str(), "{5}");
}
