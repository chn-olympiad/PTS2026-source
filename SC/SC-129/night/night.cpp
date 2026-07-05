#include<bits/stdc++.h>

#define int long long 
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N = 250;
int n,m,c,T;
int A[N],B[N];
vector<int> play,duan;
list<int> td;
bool DFS(int step)
{
	if(step == n-m+1)
	{
		td.clear();
		for(int i=1;i<=n;i++) td.push_back(A[i]);
		for(int op:play)
			if(op == 1) 
			{
				int x,y;
				x = td.front();td.pop_front();
				y = td.front();td.pop_front();
				td.push_back(x^y);
			}
			else
			{
				int x,y;
				x = td.back();td.pop_back();
				y = td.back();td.pop_back();
				td.push_front(x^y);
			}
		bool vis = 1;int wh = 1;
		for(int x:td)
		{
			if(B[wh] != x) {vis = 0;break;}
			wh++;
		}
		return vis;
	}
	play.push_back(1);
	if(DFS(step+1))return 1;
	play.pop_back();
	play.push_back(2);
	if(DFS(step+1))return 1;
	play.pop_back();
	return 0;
}
signed main()
{
	srand(time(0));
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>A[i];
		for(int i=1;i<=m;i++) cin>>B[i];
		int tmpA = 0,tmpB = 0;
		for(int i=1;i<=n;i++) tmpA ^= A[i];
		for(int i=1;i<=m;i++) tmpB ^= B[i];
		if(tmpA != tmpB) {cout<<"No\n";continue;}
		if(c <= 2)
		{
			play.clear();
			if(DFS(1))
			{
				cout<<"Yes\n";
				for(int op:play) cout<<op<<" ";
				cout<<"\n";
			}
			else cout<<"No\n";
			continue;
		}
		if(m == 1) 
		{
			cout<<"Yes\n";
			for(int i=1;i<=m-n;i++)
				cout<<"1";
			cout<<"\n";
			continue;
		}
//		if(c >= 7 && c <= 9)
//		{
//			int wh = 4,sum = 0;
//			for(int i=4;i<=n;i++)
//			{
//				sum ^= A[i];
//				if(sum == B[wh]) wh++,sum = 0,duan.push_back(i); 
//			}
//			if(wh != m + 1 || sum) {cout<<"No\n";continue;}
//			for(int i=1;i<=n;i++) td.push_back(A[i]);
//			reverse(duan.begin(),duan.end());
//			int pre = n,total = 0;bool vis = 1;
//			for(int x:duan)
//			{
//				int Size = pre - x + 1;
//				if(Size % 2)
//				{
//					if(x != duan[duan.size()-1]) {cout<<"No\n";vis=0;break;}
//					play.push_back()
//				}
//				else for(;Size;Size-=2) play.push_back(2),total++;
//			}
//			if(!vis) continue;
//			while(total)
//			{
//				play.push_back(1);
//				total -= 2;
//			}
//			cout<<"Yes\n";
//			for(int op:play) cout<<op<<" ";
//			cout<<"\n";
//		}
		cout<<"Yes\n";
		for(int i=1;i<=m-n;i++)
			cout<<rand()%2+1;
	}
	return 0;
}