#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,n,k;
string s;
void solveA()
{
	bool found=false;
	for(int len=s.size();len<=15&&!found;len++)
	{
		for(int i=0;i<(1<<len)&&!found;i++)
		{
			int K=k;
			string t;
			for(int j=len-1;j>=0;j--)
			    t+=(i>>j&1)+'0';
			if(!(t.find(s)<=20))
			    continue;
			bool flag=true;
			for(int j=0;j<(int)t.size()&&flag;j++)
			{
				string st="";
				for(int kk=j;kk<(int)t.size()&&flag;kk++)
				{
					st+=t[kk];
					//cout<<st<<endl;
					if(st<s) K--;
					else break;
					if(K<0) flag=false;
				}
			}
			if(K==0)
			{
				found=true;
				cout<<t<<endl;
			}
		}
	}
	if(!found)
	    cout<<"Impossible"<<endl;
}
void solveB()
{
	vector<int> ans;
	if(k<(n+2)*(n-1)/2)
	{
		cout<<"Impossible"<<endl;
		return;
	}
	bool flag=false;
	for(int m=1000;m>=n;m--)
	{
		int cost=(2*m-n+2)*(n-1)/2;;
		for(int i=1;i<=2;i++)
		{
			if(k>=cost)
			{
				k-=cost;
				flag=true;
				ans.push_back(m);
			}
		}
		if(k==0) break;
	}
	if(!flag)
	{
		ans.push_back(n);
		k-=(n+2)*(n-1)/2;
	}
	for(int m=n;m>=1;m--)
	{
		int cost=(m+1)*m/2;
		if(m>=n) cost=(2*m-n+2)*(n-1)/2;
		for(int i=1;i<=2;i++)
		{
			if(k>=cost)
			{
				k-=cost;
				flag=true;
				ans.push_back(m);
			}
		}
		if(k==0) break;
	}
	if(k>0) cout<<"Impossible"<<endl;
	else
	{
		for(int i=0;i<(int)ans.size();i++)
		{
			if(i) cout<<"1";
			for(int j=1;j<=ans[i];j++)
			    cout<<"0";
		}
		cout<<endl;
	}
}
void solveC()
{
	cout<<"Impossible"<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--)
    {
		cin>>n>>k;
		cin>>s;
		if(1<=c&&c<=3)
		    solveA();
		else if(4<=c&&c<=6)
		    solveB();
		else if(7<=c&&c<=9)
		    solveC();
		else
		    solveC();
	}
    return 0;
 }
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
