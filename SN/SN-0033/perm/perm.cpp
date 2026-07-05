// SN-0033 ZhangJiaNing XiAnJiaoTongDaXueFuShuZhongXue
#include "perm.h"
#include <algorithm>
const int N = 30000;
int A[N + 15];
int Pre[N + 15];
int Suf[N + 15];
bool Vis[N + 15];
struct Info
{
	int val;
	int from;
	int to;
	bool operator<(const Info & b)
	{
		return val < b.val;
	}
};
std::vector<Info> Req;
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    for (int i = 0; i <= n - 1; i++)
    {
    	A[i] = -1;
    	Pre[i] = 0;
    	Suf[i] = 0;
    	Vis[i] = false;
    }
    Req.clear();
    int pos = n - 1;
    for (int i = 0; i <= n - 2; i++)
    {
    	Pre[i] = query(i + 1, n - 1);
    	if (Pre[i] == 0)
    	{
    		pos = i;
    		break;
		}
	}
    for (int i = n - 1; i > pos; i--)
    	Suf[i] = query(0, i - 1);
    A[pos] = 0;
    Vis[0] = true;
    int last = -1;
    for (int i = 0; i <= pos; i++)
    	if (i == 0 || Pre[i] < Pre[i - 1])
    	{
			A[i] = Pre[i];
			Vis[Pre[i]] = true;
			if (last != -1) Req.push_back({A[last], last + 1, i});
			last = i;
		}
	last = -1;
    for (int i = n - 1; i >= pos; i--)
    	if (i == n - 1 || Suf[i] < Suf[i + 1])
    	{
			A[i] = Suf[i];
			Vis[Suf[i]] = true;
			if (last != -1) Req.push_back({A[last], i + 1, last});
			last = i;
		}
	std::sort(Req.begin(), Req.end());
	while (Req.size() && Req.back().from == Req.back().to) Req.pop_back();
    int p = n - 1;
    while (p >= 0 && Vis[p]) p--;
    while (Req.size())
    {
    	A[Req.back().from] = p;
    	Req.back().from++;
    	Vis[p] = true;
    	p--;
    	while (Req.size() && Req.back().from == Req.back().to) Req.pop_back();
    	while (p >= 0 && Vis[p]) p--;
	}
	std::vector<int> B;
	for (int i = 0; i <= n - 1; i++)
		B.push_back(A[i]);
	return B;
}
