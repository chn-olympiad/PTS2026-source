#include<bits/stdc++.h>
#define ll long long
using namespace std;
int n,k;
string a;
string ss,ans;
void dfs(int v)
{//	
	if(v==16)return;
	string s;
	for(int i=0;i<v;i++)s=s+ss[i];//
	if(v>=n&&(ans==""||s.size()<ans.size()))
	{//if(s=="0101")cout<<114514<<endl;
		bool ee=0;
		for(int l=0;l<s.size()-n+1;l++)
		{
			bool e=1;
			for(int i=0;i<n;i++)
			{
				if(s[l+i]!=a[i])e=0;
			}
			if(e)ee=1;
		}	
		if(ee)
		{
			int sum=0;
			for(int l=0;l<s.size();l++)
			{
				for(int r=l;r<s.size();r++)
				{			
					if(s[r]>a[r-l])break;
					if(s[r]<a[r-l])
					{
						sum+=s.size()-r;break;
					}	
					if(r-l>=n-1)break;
					sum++;												
				}
				//if(s=="0101")cout<<sum<<endl;
			}
			if(sum==k)ans=s;//if(s=="10")cout<<sum<<endl;
		}
		
	}
	ss[v]='0';
	dfs(v+1);
	ss[v]='1';
	dfs(v+1);
}
int f[3010];
int g[3010],gg[3010];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int c,t;
	cin>>c>>t;
	ss="000000000000000";
	while(t--)
	{
		cin>>n>>k>>a;
		if(c>=1&&c<=3)
		{
			ans="";
			dfs(0);
			if(ans=="")cout<<"Impossible\n";
			else cout<<ans<<'\n';
			continue;
		}	
		if(c>=4&&c<=6)
		{
			memset(g,0x3f3f3f3f,sizeof g);
			memset(f,0,sizeof f);
			string s=' '+a;
			for(int len=k;len>=1;len--)
			{
				for(int i=1;i<n;i++)
				{
					f[len]+=max(0,len-i+1);
					
				}//cout<<f[len]<<endl;
				g[0]=0;
				if(f[len]<=k&&len>=n)
				{//cout<<114514<<endl;
					if(len<g[f[len]])g[f[len]]=len,gg[f[len]]=len;
				}
				for(int i=f[len]+1;i<=k;i++)
				{
					if(g[i-f[len]]+len+1<g[i])
					{
						g[i]=g[i-f[len]]+len+1;
						gg[i]=len;
					}	
				}
			}
			//cout<<g[18]<<endl;
			if(g[k]==0x3f3f3f3f)cout<<"Impossible\n";
			else
			{
				bool e=0;
				while(k)
				{
					if(!e)e=1;
					else cout<<1;
					for(int j=0;j<gg[k];j++)cout<<0;
					k-=f[gg[k]];
				}
				cout<<'\n';			
			}			
			//cout<<endl;
		}
		if(c>6)cout<<"Impossible\n";
	}
	return 0;
}

