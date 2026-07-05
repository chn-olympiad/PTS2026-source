#include <fstream>
#include <vector>

using namespace std;

ifstream fin("industy.in");
ofstream fout("industry.out");

const int kN = 1e5 + 1;

int C, n, m;
vector<int> e[kN], vec[kN];

int main() {
	fin.tie(0)->sync_with_stdio(0);
	fin >> C >> n;
	for (int i = 1, x, y; i <= n; i++)
		fin >> x >> y, e[x].push_back(y), e[y].push_back(x);
	fin >> m;
	return 0;
}