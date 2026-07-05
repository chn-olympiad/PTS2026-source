#include<iostream>
#include<cstdio>
#include<cmath>
#include<algorithm>
#include<string>
#include<cstring>
using namespace std;
int c,t;
int n,m;
int a[100010],b[100010],v[100],s[10010],f[100010],l,r,gg;
int ff;
int jj(int a,int b)
{
    return a^b;    

}
void sss()
{

	if(gg==2) return;
	memset(f,0,sizeof(f));
	l=5001,r=5000;
	for(int i=1;i<=n;i++)
		f[++r]=a[i];
	for(int i=1;i<=n-m;i++)
	{
        if(s[i]==1) f[++r]=jj(f[l],f[l+1]),l+=2;
        if(s[i]==2) f[--l]=jj(f[r],f[r-1]),r-=2;

	}
	gg=0;
	for(int i=1;i<=m;i++)
	{
		if(f[l+i-1]!=b[i]) {gg=1;break;}
	}
	if(gg==0)
	{
		gg=2;
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)
			cout<<s[i]<<" ";
		cout<<endl;
		
	}
}
void ss(int k,int now)
{
	if(now>k) {sss();return;}
	for(int i=1;i<=2;i++){
		s[now]=i;ss(k,now+1);
	}
}
int main()
{
    freopen("recollecter.in","r",stdin);
    freopen("recollecter.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
    	cin>>n>>m;
    	for(int i=1;i<=n;i++)
    		scanf("%d",a+i);
    	for(int i=1;i<=m;i++)
    		scanf("%d",b+i);
    	memset(v,0,sizeof(v));
    	if(m==1)
    	{
            for(int i=2;i<=n;i++)
            {
            	a[i]=a[i]^a[i-1];
            }
            if(a[n]==b[1]) {cout<<"Yes"<<endl;for(int i=1;i<=n-m;i++) cout<<1<<" ";cout<<endl;}
            else cout<<"No"<<endl;
    	}
    	else{    	gg=0;
    	ss(n-m,1);
    	if(gg!=2) cout<<"No"<<endl;}
    }

for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);for(int i=1;i<=n;i++)
    		scanf("%d",a+i);
    
    cout<<91823;
    return 0;

}