#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

class PmergeMe {
private:
  std::vector<int> v_data;
  std::deque<int> d_data;

  template <typename Container>
  void printContainer(const Container &data, const std::string &str) {
    std::cout << str;
    for (size_t i = 0; i < data.size() && i < 5; ++i) {
      std::cout << " " << data[i];
    }
    if (data.size() > 5)
      std::cout << " [...]";
    std::cout << std::endl;
  }

  template <typename Container>
  void fordJohnsonSort(Container &data)
  {
    size_t n = data.size();
    Container indexes;
    for (size_t i = 0; i < n; i++)
      indexes.push_back(i);
    sortIndexes(indexes, data);
    Container sorted;
    for (size_t i = 0; i < n; i++)
      sorted.push_back(data[indexes[i]]);
    data = sorted;
  }

  template <typename Container>
  void sortIndexes(Container &indexes, const Container &data)
  {
    size_t n = indexes.size();
    if (n <= 1)
      return;
    Container larger;
    Container smaller(data.size());
    for (size_t i = 0; i < n / 2; i++) {
      size_t num = i * 2;
      int first = indexes[num];
      int second = indexes[num + 1];
      if (data[first] < data[second])
        std::swap(first, second);
      larger.push_back(first);
      smaller[first] = second;
    }
    sortIndexes(larger, data);
    Container result;
    result.push_back(smaller[larger[0]]);
    for (size_t i = 0; i < larger.size(); i++)
      result.push_back(larger[i]);
    bool odd = (n % 2 != 0);
    int oddElement = odd ? indexes[n - 1] : 0;
    size_t total = larger.size() + (odd ? 1 : 0);
    size_t previous = 1;
    size_t current = 3;
    while (previous < total) {
      size_t last = std::min(current, total);
      for (size_t i = last; i > previous; i--) {
        int pending;
        size_t end;
        if (i > larger.size()) {
          pending = oddElement;
          end = result.size();
        }
        else {
          pending = smaller[larger[i - 1]];
          end = previous + last - 1;
        }
        size_t start = 0;
        while (start < end) {
          size_t middle = (start + end) / 2;
          if (data[result[middle]] < data[pending])
            start = middle + 1;
          else
            end = middle;
        }
        result.insert(result.begin() + start, pending);
      }
      size_t next = current + 2 * previous;
      previous = current;
      current = next;
    }
    indexes = result;
  }

  bool isValidNumber(const std::string &str);

public:
  PmergeMe();
  ~PmergeMe();
  PmergeMe(const PmergeMe &other);
  PmergeMe &operator=(const PmergeMe &other);
  void parseInput(int argc, char **argv);
  void sortAndMeasure();
};

#endif
