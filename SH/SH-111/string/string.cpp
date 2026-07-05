#include<bits/stdc++.h>
using namespace std;
const long long INF=1e9;
long long cid,t,n,k,f[3005][2];
pair<int,int>pre[3005][2];
string s;
long long ffg(long long x)
{
	long long L=min(n-1,x);
	return L*(x+1)-L*(L+1)/2;
}
long long get(long long lim)
{
	long long l=1,r=INF,ans=0;
	while(l<=r)
	{
		long long mid=(l+r)/2,L=min(n-1,mid);
		if(L*(mid+1)-L*(L+1)/2<=lim) ans=mid,l=mid+1;
		else r=mid-1;
	}
	return ans;
}
void solve1()
{
	cin>>n>>k;
	cin>>s;
	s="$"+s;
	for(int i=0;i<=k+1;i++) pre[i][0]=pre[i][1]={0,0};
	f[0][0]=0;
	f[0][1]=INF;
	for(int i=1;i<=k+1;i++) f[i][0]=f[i][1]=INF;
	for(int i=1;i<=k;i++)
	{
		long long res=get(i);
		for(int j=1;j<=res;j++)
		{
			if(f[i-ffg(j)][0]+j+1<f[i][0])
			{
				f[i][0]=f[i-ffg(j)][0]+j+1,pre[i][0]={j,0};
			}
			if(j>=n&&f[i-ffg(j)][0]+j+1<f[i][1]) f[i][1]=f[i-ffg(j)][0]+j+1,pre[i][1]={j,0};
			if(f[i-ffg(j)][1]+j+1<f[i][1]) f[i][1]=f[i-ffg(j)][1]+j+1,pre[i][1]={j,1};
		}
	}
	if(f[k][1]==INF)
	{
		cout<<"Impossible\n";
		return;
	}
	long long cur=k,id=1;
	string fin="";
	while(cur)
	{
		if(cur!=k) fin+='1';
		auto tmp=pre[cur][id];
		for(int i=1;i<=tmp.first;i++) fin+='0';
		cur-=ffg(tmp.first);
		id=tmp.second;
	}
	reverse(fin.begin(),fin.end());
	cout<<fin<<"\n";
}
bool cmp(string u,string v)
{
	int lu=(int)u.size(),lv=(int)v.size();
	for(int i=0;i<min(lu,lv);i++)
	{
		if(u[i]<v[i]) return 1;
		else if(u[i]>v[i]) return 0;
	}
	return (lu<lv);
}
void solvebl()
{
	cin>>n>>k;
	cin>>s;
	for(int len=1;len<=15;len++)
	{
		for(int S=0;S<(1ll<<len);S++)
		{
			string t="";
			for(int j=0;j<len;j++) t+=((S>>j)&1)+'0';
			long long ans=0;
			bool flag=0;
			for(int i=0;i<(int)t.size();i++)
			{
				for(int j=1;j<=(int)t.size()-i;j++)
				{
					string tmp="";
					for(int k=i;k<=i+j-1;k++) tmp+=t[k];
					ans+=cmp(tmp,s);
					if(tmp==s) flag=1;
				}
			}
			if(flag&&ans==k)
			{
				cout<<t<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
void solve2()
{
	cin>>n>>k>>s;
	for(int sum=0;sum<=3000;sum++)
	{
		for(int L=0;L<=min(sum,3000);L++)
		{
			int P=sum-L;
			if(L*(L+1)/2+(n-1)*L+n*(n+1)/2-1+P*(P+1)/2+P*(n+L)==k)
			{
				for(int i=1;i<=P;i++) cout<<0;
				for(int i=0;i<n;i++) cout<<1;
				for(int i=1;i<=L;i++) cout<<0;
				cout<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
void solve3()
{
	cin>>n>>k>>s;
	s="$"+s;
	long long L=0,R=0;
	for(int i=1;i<=n-1;i++)
	{
		if(s[i]=='0'&&s[i+1]=='1')
		{
			L=i,R=n-i;
			break;
		}
	}
	cerr<<L<<","<<R<<"\n";
	for(int sum=0;sum<=3000;sum++)
	{
		for(int P=0;P<=min(sum,3000);P++)
		{
			int V=sum-P;
			if(L+R+L*(L-1)/2+V*(V+1)/2+(L+R+V)*P+P*(P+1)/2==k)
			{
				for(int i=1;i<=P;i++) cout<<0;
				for(int i=1;i<=L;i++) cout<<0;
				for(int i=1;i<=R;i++) cout<<1;
				for(int i=1;i<=V;i++) cout<<0;
				cout<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
int main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>cid>>t;
	if(10<=cid&&cid<=12)
	{
		while(t--) solve3();
	}
	if(7<=cid&&cid<=9)
	{
		while(t--) solve2();
		return 0;
	}
	if(1<=cid&&cid<=3)
	{
		while(t--) solvebl();
		return 0;
	}
	if(4<=cid&&cid<=6)
	{
		while(t--) solve1();
	}
	return 0;
}
/*
4 1
7 2000
0000000

4 1
6 2000
000000

4 1
46 964
0000000000000000000000000000000000000000000000

1 1
4 20
1100

7 1
7 1997
1111111

7 1
1 1997
1

10 1
31 717
0000011111111111111111111111111

1 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
