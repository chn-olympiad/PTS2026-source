#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,ans;
int b[N],mnrt;
vector<int>st,ed;
vector<int>e[N];
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	if(c==1)
	{
		cin>>n>>m;
		//93072 97658 0 1 4
		for(int x,y,i=1;i<n;i++)
			cin>>x>>y,
			e[x].push_back(y),
			e[y].push_back(x),
			b[x]++,b[y]++;
		for(int i=1;i<=n;i++)
			if(b[i]==n-1)
			{mnrt=i;break;}
		for(int s,t,ox,oy,r;m;m--)
		{
			ans=0;
			cin>>s>>t>>ox>>oy>>r;
			
			st.clear();ed.clear();
			if(ox)
			{
				st.push_back(s);
				st.push_back(t);
				if(s!=mnrt&&t!=mnrt)
					st.push_back(mnrt);
			}
			else st.push_back(s);
			if(oy)
			{
				ed.push_back(s);
				ed.push_back(t);
				if(s!=mnrt&&t!=mnrt)
					ed.push_back(mnrt);
			}
			else ed.push_back(t);
//			if(s==93072&&t==97658)
//				cout<<st.size()<<' '<<ed.size()<<' '<<mnrt<<'\n';
			for(auto x:st)
			{
				if(x==mnrt)
				{
					for(auto y:ed)
					{
						if(y==x)ans++;
						else ans+=(r>1);
					}
				}
				else
				{
					for(auto y:ed)
					{
						if(y==x)ans++;
						else if(y==mnrt)
							ans+=(r>1);
						else ans+=(r>2);
					}
				}
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
	return 0;
}
