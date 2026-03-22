#define BOOST_TEST_MODULE yk_cumsum_test_module
#include <boost/test/included/unit_test.hpp>

#include <yk/cumsum.hpp>

#include <vector>

BOOST_AUTO_TEST_SUITE(cumsum)

constexpr int add(int a, int b) { return a + b; }

constexpr int minus(int x) { return -x; }

constexpr int zero() { return 0; }

using CS = yk::cumsum<int, add, minus, zero>;

BOOST_AUTO_TEST_CASE(basic_operation)
{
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

#if __cplusplus >= 202003L

static_assert([]() constexpr { return CS{3, 1, 4}.extract() == std::vector{0, 3, 4, 8}; }());

#endif

BOOST_AUTO_TEST_SUITE_END()
