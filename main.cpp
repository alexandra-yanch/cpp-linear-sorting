#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
struct Data {
  int id;
  string s;
};
void countSort(vector<Data> &v) {
  if (v.size() <= 1) {
    return;
  }
  int mx = v[0].id;
  int mn = v[0].id;
  for (const Data &x : v) {
    mx = max(x.id, mx);
    mn = min(x.id, mn);
  }
  vector<int> cnt(mx - mn + 1);
  for (const Data &x : v) {
    ++cnt[x.id - mn];
  }
  for (size_t i = 1; i < cnt.size(); ++i) {
    cnt[i] += cnt[i - 1];
  }
  vector<Data> result(v.size());
  for (int i = v.size() - 1; i >= 0; --i) {
    int x = v[i].id - mn;
    result[cnt[x] - 1] = v[i];
    --cnt[x];
  }
  v = result;
}
int main() {
  vector<Data> v;
  string line;
  while (getline(cin, line)) {
    if (line.empty()) {
      continue;
    }
    size_t tab = line.find('\t');
    if (tab == string::npos) {
      continue;
    }
    Data x;
    x.id = stoi(line.substr(0, tab));
    x.s = line.substr(tab + 1);
    v.push_back(x);
  }
  countSort(v);
  for (const Data &x : v) {
    cout << setw(6) << setfill('0') << x.id << '\t' << x.s << '\n';
  }
  return 0;
}