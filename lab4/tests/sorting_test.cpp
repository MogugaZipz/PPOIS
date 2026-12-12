#include <algorithm>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "demo/Song.h"
#include "sorting/LibrarySort.h"
#include "sorting/SpreadSort.h"

namespace
{

std::vector<int> shuffledNumbers(int count)
{
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-1000, 1000);
    std::vector<int> numbers(static_cast<std::size_t>(count));
    std::generate(numbers.begin(), numbers.end(),
                  [&distribution, &generator]() { return distribution(generator); });
    return numbers;
}

} // namespace

TEST(LibrarySortTest, EmptyAndSingleElementRanges)
{
    std::vector<int> empty;
    sorting::librarySort(empty.begin(), empty.end());
    EXPECT_TRUE(empty.empty());
    std::vector<int> single{7};
    sorting::librarySort(single.begin(), single.end());
    EXPECT_EQ(single, std::vector<int>({7}));
}

TEST(LibrarySortTest, SortsShortRanges)
{
    std::vector<int> values{2, 1};
    sorting::librarySort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2}));
    std::vector<int> three{3, 1, 2};
    sorting::librarySort(three.begin(), three.end());
    EXPECT_EQ(three, std::vector<int>({1, 2, 3}));
    std::vector<int> five{5, 3, 1, 4, 2};
    sorting::librarySort(five.begin(), five.end());
    EXPECT_EQ(five, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST(LibrarySortTest, SortsDuplicatesAndReversed)
{
    std::vector<int> duplicates{3, 1, 3, 2, 1, 2};
    sorting::librarySort(duplicates.begin(), duplicates.end());
    EXPECT_EQ(duplicates, std::vector<int>({1, 1, 2, 2, 3, 3}));
    std::vector<int> reversed{6, 5, 4, 3, 2, 1};
    sorting::librarySort(reversed.begin(), reversed.end());
    EXPECT_EQ(reversed, std::vector<int>({1, 2, 3, 4, 5, 6}));
    std::vector<int> sorted{1, 2, 3, 4, 5};
    sorting::librarySort(sorted.begin(), sorted.end());
    EXPECT_EQ(sorted, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST(LibrarySortTest, SortsPlainArray)
{
    int array[7] = {9, 4, 7, 1, 8, 2, 6};
    sorting::librarySort(array, array + 7);
    EXPECT_TRUE(std::is_sorted(std::begin(array), std::end(array)));
}

TEST(LibrarySortTest, SortsVectorOfStrings)
{
    std::vector<std::string> values{"pear", "apple", "fig", "date"};
    sorting::librarySort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<std::string>({"apple", "date", "fig", "pear"}));
}

TEST(LibrarySortTest, SortsVectorOfSongs)
{
    std::vector<demo::Song> songs{
        demo::Song("Группа крови", 286),
        demo::Song("Кукла колдуна", 214),
        demo::Song("Ветер зовёт", 225),
    };
    sorting::librarySort(songs.begin(), songs.end());
    EXPECT_EQ(songs[0], demo::Song("Ветер зовёт", 225));
    EXPECT_EQ(songs[2], demo::Song("Кукла колдуна", 214));
}

TEST(LibrarySortTest, SortsDescendingWithComparator)
{
    std::vector<int> values{1, 5, 2, 9, 3};
    sorting::librarySort(values.begin(), values.end(), std::greater<int>());
    EXPECT_EQ(values, std::vector<int>({9, 5, 3, 2, 1}));
}

TEST(LibrarySortTest, SortsSongsByDurationWithLambda)
{
    std::vector<demo::Song> songs{
        demo::Song("Группа крови", 286),
        demo::Song("Кукла колдуна", 214),
        demo::Song("Ветер зовёт", 225),
    };
    sorting::librarySort(songs.begin(), songs.end(),
                         [](const demo::Song& left, const demo::Song& right) {
                             return left.durationSeconds() < right.durationSeconds();
                         });
    EXPECT_EQ(songs[0].durationSeconds(), 214);
    EXPECT_EQ(songs[2].durationSeconds(), 286);
}

TEST(LibrarySortTest, MatchesStdSortOnShuffledHundred)
{
    std::vector<int> values = shuffledNumbers(100);
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    sorting::librarySort(values.begin(), values.end());
    EXPECT_EQ(values, expected);
}

TEST(SpreadSortTest, EmptyAndSingleElementRanges)
{
    std::vector<int> empty;
    sorting::spreadSort(empty.begin(), empty.end());
    EXPECT_TRUE(empty.empty());
    std::vector<int> single{7};
    sorting::spreadSort(single.begin(), single.end());
    EXPECT_EQ(single, std::vector<int>({7}));
}

TEST(SpreadSortTest, SortsShortRanges)
{
    std::vector<int> values{2, 1};
    sorting::spreadSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2}));
    std::vector<int> five{5, 3, 1, 4, 2};
    sorting::spreadSort(five.begin(), five.end());
    EXPECT_EQ(five, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST(SpreadSortTest, SortsDuplicatesAndEqualElements)
{
    std::vector<int> duplicates{3, 1, 3, 2, 1, 2, 3, 3};
    sorting::spreadSort(duplicates.begin(), duplicates.end());
    EXPECT_EQ(duplicates, std::vector<int>({1, 1, 2, 2, 3, 3, 3, 3}));
    std::vector<int> equal(40, 5);
    sorting::spreadSort(equal.begin(), equal.end());
    EXPECT_TRUE(std::all_of(equal.begin(), equal.end(), [](int value) { return value == 5; }));
}

TEST(SpreadSortTest, SortsPlainArray)
{
    int array[5] = {9, 4, 7, 1, 8};
    sorting::spreadSort(array, array + 5);
    EXPECT_TRUE(std::is_sorted(std::begin(array), std::end(array)));
}

TEST(SpreadSortTest, SortsVectorOfStrings)
{
    std::vector<std::string> values{"pear", "apple", "fig", "date"};
    sorting::spreadSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<std::string>({"apple", "date", "fig", "pear"}));
}

TEST(SpreadSortTest, SortsVectorOfSongs)
{
    std::vector<demo::Song> songs{
        demo::Song("Группа крови", 286),
        demo::Song("Кукла колдуна", 214),
        demo::Song("Ветер зовёт", 225),
    };
    sorting::spreadSort(songs.begin(), songs.end());
    EXPECT_EQ(songs[0], demo::Song("Ветер зовёт", 225));
    EXPECT_EQ(songs[2], demo::Song("Кукла колдуна", 214));
}

TEST(SpreadSortTest, SortsDescendingWithComparator)
{
    std::vector<int> values{1, 5, 2, 9, 3};
    sorting::spreadSort(values.begin(), values.end(), std::greater<int>());
    EXPECT_EQ(values, std::vector<int>({9, 5, 3, 2, 1}));
}

TEST(SpreadSortTest, MatchesStdSortOnShuffledHundred)
{
    std::vector<int> values = shuffledNumbers(100);
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    sorting::spreadSort(values.begin(), values.end());
    EXPECT_EQ(values, expected);
}

TEST(SpreadSortTest, HandlesDegenerateSortedInput)
{
    std::vector<int> values = shuffledNumbers(60);
    std::sort(values.begin(), values.end());
    std::vector<int> expected = values;
    sorting::spreadSort(values.begin(), values.end());
    EXPECT_EQ(values, expected);
}

TEST(SortingAgreementTest, LibraryAndSpreadProduceSameOrder)
{
    const std::vector<int> source = shuffledNumbers(80);
    std::vector<int> byLibrary = source;
    std::vector<int> bySpread = source;
    sorting::librarySort(byLibrary.begin(), byLibrary.end());
    sorting::spreadSort(bySpread.begin(), bySpread.end());
    EXPECT_EQ(byLibrary, bySpread);
}

TEST(SongTest, StoresFieldsAndValidates)
{
    const demo::Song song("Группа крови", 286);
    EXPECT_EQ(song.title(), "Группа крови");
    EXPECT_EQ(song.durationSeconds(), 286);
    EXPECT_THROW(demo::Song("", 100), std::invalid_argument);
    EXPECT_THROW(demo::Song("Песня", 0), std::invalid_argument);
    EXPECT_THROW(demo::Song("Песня", -1), std::invalid_argument);
}

TEST(SongTest, ComparesByTitleThenDuration)
{
    const demo::Song first("Ветер зовёт", 225);
    const demo::Song second("Группа крови", 286);
    const demo::Song third("Группа крови", 300);
    EXPECT_TRUE(first < second);
    EXPECT_TRUE(second < third);
    EXPECT_TRUE(third > first);
    EXPECT_TRUE(second >= third == false);
    EXPECT_TRUE(second <= third);
}

TEST(SongTest, EqualityAndPrinting)
{
    const demo::Song left("Группа крови", 286);
    const demo::Song same("Группа крови", 286);
    const demo::Song other("Группа крови", 287);
    EXPECT_TRUE(left == same);
    EXPECT_TRUE(left != other);
    std::ostringstream stream;
    stream << left;
    EXPECT_NE(stream.str().find("286"), std::string::npos);
}
