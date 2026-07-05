#include <cstdio>
#include <iostream>
#include <cstring>
#include <algorithm>
#include <cstdint>
#include <vector> 
#include <deque>
using namespace std;

deque<int> dq;

constexpr int MN = 1145;

int A[MN], B[MN];

int n, m;

bool ok = 0;

bool sve[MN];

void baoli(int r)
{
	if(r == m)
	{
		for(int i = 0; i < m; i++)
		{
			if(dq[i] != B[i + 1]) return;
		}
		ok = 1;
		return;
	}
	int a = dq.front();
	dq.pop_front();
	int b = dq.front();
	dq.pop_front();
	dq.push_back(a ^ b);
	sve[r] = 0;
	baoli(r-1);
	if(ok) return;
	dq.pop_back();
	dq.push_front(b);
	dq.push_front(a);
	
	a = dq.back();
	dq.pop_back();
	b = dq.back();
	dq.pop_back();
	dq.push_front(a ^ b);
	sve[r] = 1;
	baoli(r-1);
	if(ok) return;
	dq.pop_front();
	dq.push_back(b);
	dq.push_back(a);
}

void main1()
{
	cin >> n >> m;
	ok = 0;
	for(int i = 1; i <= n; i++) cin >> A[i];
	for(int i = 1; i <= m; i++) cin >> B[i];
	if(m == 1)
	{
		int xx = 0;
		for(int i = 1; i <= n; i++) xx ^= A[i];
		if(xx == B[1])
		{
			cout << "Yes\n";
			for(int i = 0; i < n - m; i++) cout << "1 ";
			cout<<'\n';
		}
		else
		{
			cout << "No\n";
		}
		return ;
	}
	while(dq.size())
	{
		dq.pop_back();
	}
	for(int i = 1; i<= n; i++) dq.push_back(A[i]);
	baoli(n);
	if(!ok)
	{
		cout << "No\n";
	}
	else
	{
		cout << "Yes\n";
		for(int i = n; i > m; i--)
		{
			if(sve[i]) cout << "2 ";
			else cout << "1 ";
		}
		cout<<'\n';
	}
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int C, T;
	cin >> C >> T;
	while(T--) main1();
	return 0;
}




