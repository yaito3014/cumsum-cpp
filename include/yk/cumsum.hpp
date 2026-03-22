#ifndef YK_CUMSUM_HPP
#define YK_CUMSUM_HPP

#include <initializer_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

#include <cassert>
#include <cstddef>

namespace yk {

template<class S, S (*op)(S, S), S (*inv)(S), S (*e)(), class Container = std::vector<S>>
class cumsum {
public:
  using value_type = typename Container::value_type;
  using reference = typename Container::reference;
  using const_reference = typename Container::const_reference;
  using size_type = typename Container::size_type;
  using container_type = Container;
  using iterator = typename Container::iterator;
  using const_iterator = typename Container::const_iterator;

protected:
  Container c;

  void apply(iterator iter, const_iterator sent)
  {
    iterator prev = iter++;
    for (; iter != sent; ++iter) {
      *iter = op(*prev, *iter);
      prev = iter;
    }
  }

public:
  constexpr cumsum() : c(1, e()) {}

  template<class InputIterator>
  constexpr cumsum(InputIterator iter, InputIterator sent) : c(1, e())
  {
    c.insert(c.end(), iter, sent);
    apply(c.begin(), c.cend());
  }

  constexpr cumsum(std::initializer_list<S> il) : cumsum(il.begin(), il.end()) {}

  constexpr void push_back(S const& value) { c.push_back(op(c.back(), value)); }

  constexpr void push_back(S&& value) { c.push_back(op(c.back(), std::move(value))); }

  constexpr S get(std::size_t first, std::size_t last) const { return op(inv(c[first]), c[last]); }

  constexpr container_type extract() && { return std::move(c); }
};

}  // namespace yk

#endif  // YK_CUMSUM_HPP
