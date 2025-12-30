#define BOOST_TEST_MODULE yk_cumsum_test_module
#include <boost/test/included/unit_test.hpp>

#include <yk/cumsum.hpp>

#include <vector>

BOOST_AUTO_TEST_SUITE(cumsum)

int add(int a, int b) { return a + b; }

int minus(int x) { return -x; }

int zero() { return 0; }

BOOST_AUTO_TEST_CASE(basic_operation)
{
  using CS = yk::cumsum<int, add, minus, zero>;
  {
    CS cs;
    BOOST_TEST(cs.get(0, 0) == 0);
    BOOST_TEST((std::move(cs).extract() == std::vector<int>{0}));
  }
  {
    CS cs;
    cs.push_back(3);
    cs.push_back(1);
    cs.push_back(4);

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

BOOST_AUTO_TEST_SUITE_END()
