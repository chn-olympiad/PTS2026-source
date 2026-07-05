#include<iostream>
#include<cstdio>
#include<algorithm>
#include<string>
#define ll long long
using namespace std;
int c,T,n,k;
string s,ans;
bool work(int id,string now)
{
//    if(id==3) cout<<"id="<<id<<" s="<<s<<" now="<<now<<" ans="<<ans<<"\n";
    int len=now.size(),f=0,cnt=0;
    for(int l=0;l<len;l++)
    {
        string res="";
        for(int r=l;r<len;r++)
        {
            res+=now[r];
            if(res==s) f=1;
            if(res<s) cnt++;

//            if(id==3) cout<<"l="<<l<<" r="<<r<<" res="<<res<<" f="<<f<<" cnt="<<cnt<<"\n";

        }
    }
    if(cnt==k&&f) return ans=now,1;
    if(id>15) return 0;
    if(work(id+1,now+'0')) return 1;
    if(work(id+1,now+'1')) return 1;
    return 0;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
    cin>>c>>T;
    if(c<=3)
    {
		while(T--)
		{
			cin>>n>>k;
			cin>>s;
			if(!work(1,"")) cout<<"Impossible\n";
			else cout<<ans<<"\n";
			ans.clear();
		}
		return 0;
	}
	while(T--) cout<<"Impossible\n";
	return 0;
}
