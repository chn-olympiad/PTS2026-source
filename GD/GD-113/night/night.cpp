#include<cstdio>
#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;
long long n,m;
struct node
{
	vector<long long>num;
	long long l,r;
}a,b;
bool get_ans=0;
void work(vector<long long>ans,long long cnt)
{
	if(cnt==n-m)
	{
		node cur=a;
		for(auto i:ans)
		{
			if(i==1)
			{
				long long tmp=cur.num[cur.l]^cur.num[cur.l+1];
				for(long long i=cur.l+1;i<cur.r;i++) cur.num[i]=cur.num[i+1];
				cur.num[cur.r]=tmp;
				cur.l++;
			}
			else
			{
				long long tmp=cur.num[cur.r]^cur.num[cur.r-1];
				for(long long i=cur.r-1;i>cur.l;i--) cur.num[i]=cur.num[i-1];
				cur.num[cur.l]=tmp;
				cur.r--;
			}
		}
		bool check=1;
		for(long long i=cur.l,j=1;j<=m;i++,j++)
			if(cur.num[i]!=b.num[j])
			{
				check=0;
				break;
			}
		if(check)
		{
			get_ans=1;
			cout<<"Yes\n";
			for(auto i:ans) cout<<i<<' ';
			cout<<'\n';
		}
		return;
	}
	ans.push_back(1);
	work(ans,cnt+1);
	ans.pop_back();
	if(get_ans) return;
	ans.push_back(2);
	work(ans,cnt+1);
	ans.pop_back();
	if(get_ans) return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	long long c,T;
	cin>>c>>T;
	while(T--)
	{
		get_ans=0;
		cin>>n>>m;
		a.num.resize(n+1);
		a.l=1,a.r=n;
		b.num.resize(m+1);
		b.l=1,b.r=m;
		for(long long i=1;i<=n;i++) cin>>a.num[i];
		for(long long i=1;i<=m;i++) cin>>b.num[i];
		if(n<=16&&m<=16)
		{
			work(vector<long long>(),0);
			if(!get_ans) cout<<"No\n";
		}
		else
		{
			if(m==1)
			{
				long long ans=0;
				for(long long i=1;i<=n;i++) ans^=a.num[i];
				if(ans==b.num[1])
				{
					cout<<"Yes\n";
					for(long long i=1;i<=n-m;i++) cout<<"1 ";
					cout<<'\n';
				}
				else cout<<"No\n";
			}
			else
			{
				sort(b.num.begin()+1,b.num.begin()+m+1);
				long long tot=0;
				for(long long i=1;i<=n;i++) tot^=a.num[i];
				for(long long l=1;l<=n;l++)
				{
					long long cur=0;
					for(long long r=l;r<=n;r++)
					{
						cur^=a.num[r];
						if(min(cur,tot^cur)==b.num[1]&&max(cur,tot^cur)==b.num[2])
						{
							node cur=a;
							vector<long long>ans;
							while(cur.r-cur.l+1>m)
							{
								if(cur.l+1<l)
								{
									ans.push_back(1);
									long long tmp=cur.num[cur.l]^cur.num[cur.l+1];
									for(long long i=cur.l+1;i<cur.r;i++) cur.num[i]=cur.num[i+1];
									cur.num[cur.r]=tmp;
									cur.l++;
								}
								else
								{
									ans.push_back(2);
									long long tmp=cur.num[cur.r]^cur.num[cur.r-1];
									for(long long i=cur.r-1;i>cur.l;i--) cur.num[i]=cur.num[i-1];
									cur.num[cur.l]=tmp;
									cur.r--;
								}
							}
							cout<<"Yes\n";
							for(auto i:ans) cout<<i<<' ';
							cout<<'\n';
							get_ans=1;
							break;
						}
					}
					if(get_ans) break;
				}
				if(!get_ans) cout<<"No\n";
			}
		}
	}
}