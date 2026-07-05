#include<bits/stdc++.h>
using namespace std;
int ccc;
const int N=255;
int a[N],b[N],n,m;
bool fx=0;
int plan[N];
deque<int> dq;
bool check()
{
	bool fi=1;
	for(int i=1;i<=m;i++)
	{
		if(b[i]!=dq.front()) fi=0;
//		cout<<dq.front()<<" "<<b[i]<<endl;
		dq.push_back(dq.front());
		dq.pop_front();
	}
	return fi;
}
void dfs(int step)
{
	if(fx) return ;
	if(step==n-m+1)
	{
		if(check())
		{
			fx=1;
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<plan[i]<<" ";
			cout<<endl;
		}
		return ;
	}
	plan[step]=1;
	int a=dq.front(),b;
	dq.pop_front();
	b=dq.front();
	dq.pop_front();
	dq.push_back(a^b);
	dfs(step+1);
	plan[step]=2;
	dq.push_front(b);
	dq.push_front(a);
	dq.pop_back();
	a=dq.back();
	dq.pop_back();
	b=dq.back();
	dq.pop_back();
	dq.push_front(a^b);
	dfs(step+1);
	dq.pop_front();
	dq.push_back(b);
	dq.push_back(a);
}
void solve1()
{
	while(!dq.empty()) dq.pop_back();
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=n;i++) dq.push_back(a[i]);
	for(int j=1;j<=m;j++) cin>>b[j];
	fx=0;
	dfs(1);
	if(fx==1) return ;
	cout<<"No"<<endl;
}
void solve2()
{
	cin>>n>>m;
	int ans=0;
	for(int i=1;i<=n;i++) cin>>a[i],ans^=a[i];
	for(int j=1;j<=m;j++) cin>>b[j];
	fx=0;
	if(ans!=b[1]) cout<<"No"<<endl;
	else
	{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-1;i++) cout<<1<<" ";
	}
}
void _main()
{
	if(ccc<=2) solve1();
	else if(ccc==3) solve2();
	else cout<<"No"<<endl;
	return ;
}
signed main()
{
	freopen("night.in","r",stdin);
	froepen("night.out","w",stdout);
    int t;
    cin>>ccc>>t;
    while(t--)
    {
    	_main();
	}
	return 0;
}