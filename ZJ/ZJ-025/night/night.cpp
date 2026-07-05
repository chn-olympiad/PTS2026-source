#include<iostream>
#include<vector>
using namespace std;
namespace sub1
{
vector<int>b;
int n,m,ans;
void dfs(vector<int>vec,int s)
{
	if(~ans)return;
	if(vec.size()==m){if(vec==b)ans=s;return;}
	vector<int>v1=vec,v2=vec;int len=vec.size();
	v1.push_back(v1[0]^v1[1]),v1.erase(v1.begin(),v1.begin()+2);
	v2.insert(v2.begin(),v2[len-2]^v2[len-1]),v2.pop_back(),v2.pop_back();
	dfs(v1,s<<1),dfs(v2,s<<1|1);
}
void ATRI()
{
	cin>>n>>m;
	vector<int>vec;b.clear();
	for(int i=1,x;i<=n;++i)cin>>x,vec.push_back(x);
	for(int i=1,x;i<=m;++i)cin>>x,b.push_back(x);
	ans=-1,dfs(vec,0);
	if(!~ans){cout<<"No\n";return;}
	cout<<"Yes\n";
	for(int i=0;i<n-m;++i)cout<<(ans>>n-m-1-i&1)+1<<" ";
	cout<<"\n";
}
}
namespace sub2
{
const int N=255;
int a[N];
void ATRI()
{
	int n,m;cin>>n>>m;int s=0;
	for(int i=1;i<=n;++i)cin>>a[i],s^=a[i];
	int x;cin>>x;
	if(s==x)
	{
		cout<<"Yes\n";
		for(int i=1;i<n;++i)cout<<1<<" ";
		cout<<"\n";
	}
	else cout<<"No\n";
}
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;cin>>c>>t;
	if(c<=2)while(t--)sub1::ATRI();
	if(c==3)while(t--)sub2::ATRI();
	return 0;
}