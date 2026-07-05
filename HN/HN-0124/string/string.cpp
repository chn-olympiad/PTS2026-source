#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,k,len;string s,s1;
void dfs(int v,string t)
	{
	if(s1!="")return;
	if(v==len+1)
		{
		int tag=0,ans=0;
		for(int i=0;i<t.size();i++)
			{
			string t1="";
			for(int j=i;j<t.size();j++)t1+=t[j],tag+=(t1==s),ans+=(t1<s);
			}
		//cout<<t<<' '<<s<<' '<<ans<<'\n';
		if(tag&&ans==k)s1=t;
		return;
		}
	dfs(v+1,t+'0');dfs(v+1,t+'1');
	}
void solve()
	{
	cin>>n>>k>>s;s1="";
	for(len=1;len<=15;len++)
		{
		dfs(1,"");
		if(s1!="")break;
		}
	cout<<(s1==""?"Impossible":s1)<<'\n';
	}
int c,t;
signed main()
	{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)solve();
	return 0;
	}
/*
luogu:1058570.
体验服选手，但同时也是撑不到第二年省选的低手。
初中三年时光如细水缓流，却在我的不经意间，连着我的OI，我的florr和npy一起悄然离去了。
纵使我AC了recall，恐怕也没有挽回的余地了吧。
florr:qaswed12,lv125+3s    zorr:忘了    generals:tzq114514,0+0.0+0.0+0.0+0.0(，，，可是我觉得0.0很可爱啊)
可见我搞颓仍然是个低手。算了反正说拜拜了。
 
rush暴力。
*/
