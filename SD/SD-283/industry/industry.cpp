#include<iostream>
#include<vector>
const int N=1e5+10;

using namespace std;
typedef long long ll;
vector<int>g[N];
ll read();
ll n,m,c;
struct query{
	ll s,t,ox,oy,r;
}q[N];
ll siz[N];
void dfs(ll u,ll fa)
{
	siz[u]=1;
	for(auto v:g[u])
	{
		if(v==fa)continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	n=read();
	for(int i=1;i<n;i++)
	{
		ll u=read(),v=read();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	m=read();
	bool ox0=1,ox1=1,oy0=1,oy1=1;
	for(int i=1;i<=m;i++)
	{
		ll s=read(),t=read(),ox=read(),oy=read(),r=read();
		q[i]={s,t,ox,oy,r};
		if(ox==1)ox0=0;
		else ox1=0;
		if(oy==1)oy0=0;
		else oy1=0;
	}
	if(c==1)
	{
		for(int i=1;i<=m;i++)
		{
			int ox=q[i].ox,oy=q[i].oy;
			int s=q[i].s,t=q[i].t,r=q[i].r;
			if(s==t)
			{
				cout<<1<<'\n'; 	
				continue;
			}
			if(ox==0)
			{
				if(r>=2){
					if(oy==0)cout<<"1\n";
					else{
						if(g[s].size()>1||g[t].size()>1)cout<<2<<'\n';
						else cout<<"3\n";	
					}
				}
				else{
					if(g[s].size()>1||g[t].size()>1||oy==1)
					{
						cout<<"1\n";
					}
					else cout<<"0\n";
				}
			}
			else{
				int len=3;
				if(g[t].size()>1||g[s].size()>1)
				{
					len--;
				}
				if(r>=2){
					if(oy==1)cout<<(len-1)*len/2<<'\n';
					else cout<<len<<'\n';
				}
				else{
					if(oy==0)cout<<"1\n";
					else 
					{
						if(len==3)cout<<"2\n";
						else cout<<"1\n";
					}
				}
			}
		}
		return 0;
	}
	//cout<<ox0<<ox1<<oy0<<oy1;
	if(ox0==1&&oy0==1)
	{
		if(n<=2000)
		{
			for(int i=1;i<=m;i++)
			{
				dfs(q[i].s,0); 
	
			int rp=1,cnt=0;
				for(int j=1;j<=n;j++)
				{
					//cout<<siz[i]<<' ';
					if(siz[j]>siz[q[i].t])rp++;

				}//cout<<'\n';
			//	cout<<rp<<' '<<q[i].t<<'\n';
				if(rp<=q[i].r)cout<<"1\n";
				else cout<<"0\n";
			}
		}
		return 0;
	}
	return 0;
}

ll read(){
	ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}

