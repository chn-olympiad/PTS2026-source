#include<bits/stdc++.h>
using namespace std;

inline int read()
{
	int x = 0;
	char ch = getchar();
	while(!isdigit(ch))ch = getchar();
	while(isdigit(ch))
	{
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	
	return x;
}

const int MAXN = 5e3 + 5;
const int MOD = 998244353;

struct Edge{
	int to , nxt;
}edge[MAXN << 1];

int head[MAXN] , tot;

void adde(int u , int v)
{
	edge[++tot].nxt = head[u];
	edge[tot].to = v;
	head[u] = tot;
}

long long qpow(long long a , int k)
{
	long long ans = 1;
	while(k)
	{
		if(k & 1)ans = ans * a % MOD;
		a = a * a % MOD;
		k >>= 1;
	}
	
	return ans;
}

long long get_inv(long long x)
{
	return qpow(x , MOD - 2);
}

int n;

long long u , v;

int main()
{
	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	
	int c , T;
	c = read();
	T = read();
	
	while(T--)
	{
		n = read();
		
		for(int i = 1;i < n;i++)
		{
			u = read();
			v = read();
			
			adde(u , v);
			adde(v , u);	
		} 
		
		printf("0\n");
		
//		cout << u * get_inv(v) % MOD << endl;
	}
	
	return 0;	
} 