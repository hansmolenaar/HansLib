#include <gtest/gtest.h>
#include <utility>

#include "Chute.h"
#include "SudokuDefines.h"

using namespace Sudoku;

TEST(ChuteTest, FieldBits)
{
   const auto fbits = Chute::getFields();
   for (auto fb : fbits)
   {
      ASSERT_EQ(fb.count(), NumCellsInChute);
   }

   for (auto chute1 : ChuteAll)
   {
      const auto ichute1 = std::to_underlying(chute1);
      const auto fbits1 = fbits.at(ichute1);
      for (auto chute2 : ChuteAll)
      {
         const auto ichute2 = std::to_underlying(chute2);
         const auto fbits2 = fbits.at(ichute2);
         if (chute1 != chute2)
         {
            if (ichute1 / 3 == ichute2 / 3)
            {
               ASSERT_TRUE((fbits1 & fbits2).none());
            }
            else
            {
               ASSERT_EQ((fbits1 & fbits2).count(), 9);
            }
         }
      }
   }

   ASSERT_TRUE(fbits.at(std::to_underlying(ChuteType::Horizontal0)).test(0));
   ASSERT_TRUE(fbits.at(std::to_underlying(ChuteType::Vertical0)).test(0));

   ASSERT_TRUE(fbits.at(std::to_underlying(ChuteType::Horizontal2)).test(80));
   ASSERT_TRUE(fbits.at(std::to_underlying(ChuteType::Vertical2)).test(80));
}
