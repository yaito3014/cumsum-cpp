#define BOOST_TEST_MODULE yk_cumsum_test_module
#include <boost/test/included/unit_test.hpp>

#include <yk/cumsum.hpp>

#include <algorithm>
#include <utility>
#include <vector>

#include <cstddef>

BOOST_AUTO_TEST_SUITE(cumsum)

constexpr int add(int a, int b) { return a + b; }

constexpr int minus(int x) { return -x; }

constexpr int zero() { return 0; }

BOOST_AUTO_TEST_CASE(numeric)
{
  using CS = yk::cumsum<int, add, minus, zero>;
  {
    CS cs;
    BOOST_TEST(cs.get(0, 0) == 0);
    BOOST_TEST((std::move(cs).extract() == std::vector<int>{0}));
  }
  {
    CS cs = {3, 1, 4};

    BOOST_TEST(cs.get(0, 0) == 0);
    BOOST_TEST(cs.get(0, 1) == 3);
    BOOST_TEST(cs.get(0, 2) == 4);
    BOOST_TEST(cs.get(0, 3) == 8);

    BOOST_TEST(cs.get(1, 1) == 0);
    BOOST_TEST(cs.get(1, 2) == 1);
    BOOST_TEST(cs.get(1, 3) == 5);

    BOOST_TEST(cs.get(2, 2) == 0);
    BOOST_TEST(cs.get(2, 3) == 4);

    BOOST_TEST(cs.get(3, 3) == 0);

    BOOST_TEST((std::move(cs).extract() == std::vector<int>{0, 3, 4, 8}));
  }
}

std::string concat(std::string a, std::string b)
{
  if (a.find_first_not_of('x') == std::string::npos) {
    b.erase(0, a.size());
    return b;
  } else {
    return a + b;
  }
}
std::string invert(std::string s) { return std::string(s.size(), 'x'); }
std::string empty() { return ""; }

BOOST_AUTO_TEST_CASE(string)
{
  using CS = yk::cumsum<std::string, concat, invert, empty>;

  CS cs{"a", "bc", "def", "ghij"};

  BOOST_TEST(cs.get(0, 1) == "a");
  BOOST_TEST(cs.get(0, 2) == "abc");
  BOOST_TEST(cs.get(0, 3) == "abcdef");
  BOOST_TEST(cs.get(0, 4) == "abcdefghij");

  BOOST_TEST(cs.get(1, 2) == "bc");
  BOOST_TEST(cs.get(1, 3) == "bcdef");
  BOOST_TEST(cs.get(1, 4) == "bcdefghij");

  BOOST_TEST(cs.get(2, 3) == "def");
  BOOST_TEST(cs.get(2, 4) == "defghij");

  BOOST_TEST(cs.get(3, 4) == "ghij");
}

#if __cplusplus >= 202003L

static_assert([]() constexpr { return yk::cumsum<int, add, minus, zero>{3, 1, 4}.extract() == std::vector{0, 3, 4, 8}; }());

#endif

BOOST_AUTO_TEST_SUITE_END()
