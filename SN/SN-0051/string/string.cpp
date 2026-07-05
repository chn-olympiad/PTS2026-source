//西北工业大学附属中学 Collapsarr
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

inline int read()
{
	int x = 0,f = 1;
	char ch = getchar();
	while('0'>ch||ch>'9')
	{
		if(ch=='-')
		{
			f = -1;
		}
		ch = getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x = (x<<3) + (x<<1) + ch - '0';
		ch = getchar();
	}
	return x * f;
}

const int inf = 1e18;

int f[5000],it[5000],v[5000];
string ans;

void check(string t,string s,int vul)
{
	bool F = 0;
	for(int i = 0;i+s.size()-1<t.size();i++)
	{
		bool f = 1;
		for(int j = 0;j<s.size();j++)
		{
			f &= s[j] == t[i+j];
		}
		F |= f;
	}
	if(!F)
	{
		return ;
	}
	int cnt = 0;
	for(int i = 0;i<t.size();i++)
	{
		for(int j = i;j<t.size();j++)
		{
			cnt += t.substr(i,j-i+1) < s;
		}
	}
	if(cnt==vul)
	{
		if(ans.empty()||t<ans)
		{
			ans = t;
		}
	}
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int C,T;
	cin>>C>>T;
	if(C==1||C==2||C==3)
	{
		int n,vul;
		string s;
		while(T--)
		{
			cin>>n>>vul>>s;
			ans.clear();
			for(int i = n;i<=15;i++)
			{
				for(int j = 0;j<(1ll<<i);j++)
				{
					string t;
					for(int k = 0;k<i;k++)
					{
						t.push_back((char)('0'+((j>>k)&1)));
					}
					check(t,s,vul);
					if(!ans.empty())
					{
						break;
					}
				}
			}
			if(ans.empty())
			{
				cout<<"Impossible"<<endl;
			}
			else
			{
				cout<<ans<<endl;
			}
		}
	}
	else if(C==4||C==5||C==6)
	{
		int n,V;
		string s;
		while(T--)
		{
			cin>>n>>V>>s;
			fill(f,f+5000,inf),fill(it,it+5000,0),fill(v,v+5000,0);
			f[0] = 0;
			for(int i = 1;i<=50;i++)
			{
				int cnt = 0,vul = 1;
				for(int k = 1;k<=min(i,n);k++)
				{
					vul = vul * (i - k + 1) / k;
					cnt += vul;
					if(cnt>V)
					{
						break;
					}
				}
				if(cnt>V)
				{
					break;
				}
				for(int j = 0;j+cnt<5000;j++)
				{
					if(f[j+cnt]>f[j]+i+1)
					{
						f[j+cnt] = f[j] + i + 1,it[j+cnt] = j,v[j+cnt] = i;
					}
				}
			}
			string ans;
			for(int i = n;i<=50;i++)
			{
				int cnt = 0,vul = 1;
				for(int k = 1;k<=min(i,n);k++)
				{
					vul = vul * (i - k + 1) / k;
					cnt += vul;
					if(cnt>V)
					{
						break;
					}
				}
				if(cnt>V)
				{
					break;
				}
				if(f[V-cnt]==inf)
				{
					continue;
				}
				else
				{
					string ANS;
					for(int j = 1;j<=i;j++)
					{
						ANS.push_back('0');
					}
					ANS.push_back('1');
					int itt = V - cnt;
					while(itt)
					{
						for(int j = 1;j<=v[itt];j++)
						{
							ANS.push_back('0');
						}
						ANS.push_back('1');
						itt = it[itt];
					}
					ANS.erase((--ANS.end()));
					if(ans.empty()||ans.size()>ANS.size())
					{
						swap(ans,ANS);
					}
				}
			}
			cout<<(ans.empty()?"Impossible":ans)<<endl;
		}
	}
	else
	{
		while(T--) 
		{
			cout<<"Impossible"<<endl;
		}
	}
	cerr<<clock()<<endl;
	return 0;
}

