#include<bits/stdc++.h>
using namespace std;
#define psb push_back
#define ppb pop_back
using ll=long long;
using pr=pair<ll,ll>;
constexpr long long N=1e5,M=1e5,V=1e18;
long long n,m;
int main()
{
	auto t=freopen("industry.out","r",stdin);
    vector<int> a,b;
    int x;
    while(cin>>x) a.push_back(x);
    fclose(t);
    freopen("industry8.ans","r",stdin);
    while (cin>>x) {b.push_back(x);}
    for(int i=0;i<a.size();i++)
    {
        if(a[i]==b[i])
        {
            cout<<a[i]<<" "<<i;
            break;
        } 
    }
	// freopen(".out","w",stdout);
	// ios::sync_with_stdio(0);
	// cin.tie(nullptr);
	
	return 0;
}