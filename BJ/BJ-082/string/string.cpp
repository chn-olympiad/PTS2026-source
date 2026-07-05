#include<bits/stdc++.h>
using namespace std;
const int N=205;
int c,t,n,k,ch[N],tot,tmp[N];
char s[N];
int cc;
struct Seg
{
	int x,y;
	bool operator<(Seg o)
	{
		if(x!=o.x)return x<o.x;
		return y<o.y;
	}
	bool operator==(Seg o)
	{
		return x==o.x&&y==o.y;
	}
}seg[N*N],str;
void A()
{
	int sta=0,nm;
	for(int i=0;i<n;i++)sta=((sta<<1)|(s[i]-'0'));
	for(int m=n;m<=15;m++)
	{
		for(int i=0;i<(1<<(m-n));i++)
		{
			for(int l=0;l+n-1<m;l++)
			{
				nm=0;
				for(int j=0;j<l;j++)nm=((nm<<1)|((i>>j)&1));
				for(int j=l;j<l+n;j++)nm=((nm<<1)|(s[j-l]-'0'));
				for(int j=l+n;j<m;j++)nm=((nm<<1)|((i>>(j-n))&1));
				// cout<<m<<' '<<nm<<endl;
				tot=0;
				for(int x=0;x<m;x++)
				{
					for(int y=x;y<m;y++)
					{
						tot++;
						seg[tot].x=(((nm>>(m-y-1))&((1<<(y-x+1))-1))<<(15-(y-x+1))),seg[tot].y=y-x+1;
						if(x==l&&y==l+n-1)str=seg[tot];
						// cout<<x<<' '<<y<<' '<<seg[tot].x<<endl;
					}
				}
				sort(seg+1,seg+tot+1);
				for(int j=1;j<=tot;j++)
				{
					if(seg[j]==str)
					{
						// cout<<seg[j].x<<' '<<seg[j].y<<' '<<str.x<<' '<<str.y<<endl;
						if(j==k+1)
						{
							for(int p=m-1;p>=0;p--)cout<<((nm>>p)&1);
							cout<<"\n";
							return;
						}
						break;
					}
				}
				// cout<<endl;
			}
		}
	}
	cout<<"Impossible\n";
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		if(c<=3)
		{
			A();
			continue;
		}
	}
	return 0;
}