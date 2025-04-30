#include <iostream>
#include <vector>

int main() {
  std::vector<int> x;
  x.push_back(1);
  x.push_back(2);
  x.push_back(3);

  // Get an iterator
  std::vector<int>::iterator it = x.begin();

  int j = 0;
  for (; it != x.end(); it++) {
    x.push_back(j); // Uh oh!
    j++;
    std::cout << *it << std::endl;
  }
}
