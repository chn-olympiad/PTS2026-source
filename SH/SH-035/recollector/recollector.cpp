#include<bits/stdc++.h>
using namespace std;
const long long P=998244353;
int c,t,n,u,v,num[5010],f[5010],to[5010],d[5010],l,r,e[5010],sum[5010],h[5010],o[5010],sum0,child[5010];
int a[5010][5010],g[5010][5010];
bool le[5010];
long long ans,po[5010];
struct point
{
	long long a[5010],po[5010];
	int l;
}b[5010];
void bfs()
{
	l=0;r=1;d[1]=1;f[1]=0;v=0;
	while(l<r)
	{
	//	cout<<l<<" "<<r<<endl;
		l++;
		for(int i=1;i<=num[d[l]];i++)
		{
			if(a[d[l]][i]!=f[d[l]])
			{
				f[a[d[l]][i]]=d[l];
				r++;
				d[r]=a[d[l]][i];
				to[d[l]]++;
				sum[d[l]]++;
				g[d[l]][sum[d[l]]]=a[d[l]][i];
			}
		}
		if(!to[d[l]])
		{
			v++;
			e[v]=d[l];
			le[d[l]]=1;
		}
	}
	return;
}
/*
long long gcd(long long a,long long b)
{
	while(b)
	{
		a%=b;
		swap(a,b);
	}
	return a;
}
* */
long long xx(long long m,long long n)
{
	if(n==1)
		return m;
	long long k=xx(m,n/2);
	k=k*k%P;
	if(n%2==1)
		k=k*m%P;
	return k;
}
long long mo(long long a)
{
	long long re=a;
	re=re*re%P;
	re=re*a%P;
	re=re*re%P;
	re=re*a%P;
	re=re*re%P;
	re=re*re%P;
	re=re*a%P;
	re=re*re%P;
	re=re*a%P;
	re=re*re%P;
	for(int i=1;i<=23;i++)
	{
		re=re*re%P;
		re=re*a%P;
	}
	return re;
	//return xx(a%P,P-2);
}
void minu(int m)
{
	to[f[m]]--;
	if(!to[f[m]])
	{
		r++;
		e[r]=f[m];
	}
}
void dfs(int m,int step)
{
	if(step==sum[m])
	{
		long long h0=1;
		for(int i=1;i<=sum[m];i++)
		{
			h0=h0*h[i]%P;
		}
		for(int i=1;i<=sum[m];i++)
		{
		//	cout<<h0<<" "<<o[i]<<" "<<sum0<<endl;
			
			long long t=h0*o[i]%P*mo(sum0)%P;
		//	cout<<t<<endl;
			po[o[i]+1]+=t;
		//	cout<<P+1-t<<" "<<child[g[m][i]]<<endl;
			ans+=(P+h0-t)*child[g[m][i]]%P;
		//	cout<<"ans:"<<ans<<endl;
		}
		//cout<<endl;
		return;
	}
	step++;
	for(int i=0;i<b[g[m][step]].l;i++)
	{
		h[step]=b[g[m][step]].a[i];
		o[step]=b[g[m][step]].po[i];
		sum0+=o[step];
		dfs(m,step);
		sum0-=o[step];
	}
	step--;
	return;
}
void fi(int m)
{
	//cout<<m<<endl;
	child[m]=1;
	for(int i=1;i<=sum[m];i++)
	{
		child[m]+=child[g[m][i]];
	}
	memset(po,0,sizeof(po));
	dfs(m,0);
	ans%=P;
	for(int i=1;i<=child[m];i++)
	{
		if(po[i])
		{
			
			b[m].a[b[m].l]=po[i]%P;
			b[m].po[b[m].l]=i;
			b[m].l++;
		//	cout<<m<<" "<<b[m].l<<" "<<po[i]%P<<" "<<i<<endl;
		}
	}
	minu(m);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	for(int t1=1;t1<=t;t1++)
	{
		memset(a,0,sizeof(a));
		memset(num,0,sizeof(num));
		memset(le,0,sizeof(le));
		memset(to,0,sizeof(to));
		memset(g,0,sizeof(g));
		memset(e,0,sizeof(e));
		memset(sum,0,sizeof(sum));
		memset(f,0,sizeof(f));
		memset(child,0,sizeof(child));
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++)
			b[i].l=0;
		for(int i=1;i<n;i++)
		{
			cin>>u>>v;
			num[u]++;
			num[v]++;
			a[u][num[u]]=v;
			a[v][num[v]]=u;
		}
		//cout<<"heyiwei"<<endl;
		bfs();
		l=0;
		r=v;
	//	cout<<v<<endl;
		/*
		for(int i=1;i<=n;i++)
			cout<<to[i]<<" "<<f[i]<<" "<<le[i]<<endl;
			*/
		
		while(l<r)
		{
			l++;
			if(le[e[l]])
			{
				b[e[l]].a[0]=1;
				b[e[l]].po[0]=1;
				b[e[l]].l=1;
				child[e[l]]=1;
				minu(e[l]);
			}
			else
			{
				
				fi(e[l]);
				//cout<<"  "<<e[l]<<" "<<ans<<endl;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}
