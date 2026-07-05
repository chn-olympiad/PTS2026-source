#include<bits/stdc++.h>
using namespace std;
long long s=0,mo=998244353,f[5010],b[5010],pw[10010];
int C,T,n,m;
vector<int>a[5010];
struct jg
{
	int x;
	long long y;
};
vector<jg>t[5010];
long long po(long long x,long long y)
{
	long long s=1;
	for(;y>0;y=y>>1)
	{
		if(y&1)
		{
			s=s*x%mo;
		}
		x=x*x%mo;
	}
	return s;
}
bool cp(jg a,jg b)
{
	return a.x<b.x;
}
void p(int x,int fa)
{
	b[x]=1;
	int y=0;
	for(int v:a[x])
	{
		if(v!=fa)
		{
			p(v,x);
			b[x]+=b[v];
			if(t[y].size()<t[v].size())
			{
				y=v;
			}
		}
	}
	if(fa&&a[x].size()==1)
	{
		t[x].push_back({1,1});
		return;
	}
	int m=0;
	f[0]=1;
	for(int v:a[x])
	{
		if(v!=fa&&v!=y)
		{
			m+=t[v][t[v].size()-1].x;
			for(int i=m;i>=0;i--)
			{
				f[i]=0;
				for(jg j:t[v])
				{
					if(j.x>i)
					{
						break;	
					}	
					f[i]=(f[i]+f[i-j.x]*j.y)%mo;
				}
			}
		}
	}
	int v=y;
	for(jg j:t[v])
			{
				long long z=0;
				for(int i=0;i<=m;i++)
				{	
					//if(f[i]) 	
					z=(z+j.y*f[i]%mo*pw[i+j.x]%mo*j.x)%mo;
				}
				s=(s+b[v]*(mo+j.y-z))%mo;
				//cout<<x<<' '<<v<<' '<<b[v]<<' '<<b[v]*(mo+1-z)%mo<<"\n";
				t[x].push_back({j.x+1,z});
			}
			m+=t[v][t[v].size()-1].x;
			for(int i=m;i>0;i--)
			{
				f[i]=0;
				for(jg j:t[v])
				{
					if(j.x>i)
					{
						break;	
					}	
					f[i]=(f[i]+f[i-j.x]*j.y)%mo;
				}
			}
			t[v].clear();
	for(int v:a[x])
	{
		if(v!=fa&&v!=y)
		{
			int M=m;
			m-=t[v][t[v].size()-1].x;
			for(int i=0;i<=m;i++)
			{
				f[i]=f[i+t[v][0].x]*po(t[v][0].y,mo-2)%mo;
				for(jg j:t[v])
				{
					if(j.x+i>M)
					{
						break;	
					}
					f[j.x+i]=(f[j.x+i]-f[i]*j.y)%mo;
				}
			}
			for(jg j:t[v])
			{
				long long z=0;
				for(int i=0;i<=m;i++)
				{	
					//if(f[i]) 	
					z=(z+j.y*f[i]%mo*pw[i+j.x]%mo*j.x)%mo;
				}
				s=(s+b[v]*(mo+j.y-z))%mo;
				//cout<<x<<' '<<v<<' '<<b[v]<<' '<<b[v]*(mo+1-z)%mo<<"\n";
				t[x].push_back({j.x+1,z});
			}
			m+=t[v][t[v].size()-1].x;
			for(int i=m;i>0;i--)
			{
				f[i]=0;
				for(jg j:t[v])
				{
					if(j.x>i)
					{
						break;	
					}	
					f[i]=(f[i]+f[i-j.x]*j.y)%mo;
				}
			}
			t[v].clear();
		}
	}
	vector<jg>T;
	sort(t[x].begin(),t[x].end(),cp);
	for(int i=0;i<t[x].size();i++)
	{
		if(i==t[x].size()-1||t[x][i].x!=t[x][i+1].x)
		{
			T.push_back(t[x][i]); 
			//cout<<x<<' '<<t[x][i].x<<' '<<t[x][i].y<<"\n";
		}
		else
		{
			t[x][i+1].y+=t[x][i].y;
			if(t[x][i+1].y>=mo)
			{
				t[x][i+1].y-=mo;
			}
		}
	}
	t[x]=T;
	for(int i=0;i<=m;i++)
	{
		f[i]=0;
	}
}
int main()
{
	//cout<<(9)*po(4,mo-2)%mo<<' '<<(249561092+499122180)%mo;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	for(int i=1;i<=10000;i++)
	{
		pw[i]=po(i,mo-2);
	}
	cin>>C>>T;
	for(;T--;)
	{
		s=0;
		cin>>n;
		for(int i=1,x,y;i<n;i++)
		{
			cin>>x>>y;
			a[x].push_back(y);
			a[y].push_back(x);
		}
		p(1,0);
		for(int i=1;i<=n;i++)
		{
			a[i].clear();
			t[i].clear();
		}
		s=(s+mo)%mo;
		cout<<s<<"\n"; 
	}
}
