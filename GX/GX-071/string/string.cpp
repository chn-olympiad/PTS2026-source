#include<iostream>
#include<cstdio>
#include<cmath>
#include<algorithm>
#include<string>
#include<cstring>
using namespace std;
int c,t;
int n,k,i;
string s1;
int a[15],s[15],flag=0;
void sss()
{
	
		int f=k,ff=0;
	
	for(int j=0;j+n-1<i;j++)
	{
		int f0=0;
		for(int g=j;g<=j+n-1;g++)
		{
            if(a[g]!=s[g-j]) {f0=1;break;}
		}
		if(f0==0) ff=1;
	}
	
	if(ff==0) return ;
	for(int j=1;j<=i;j++)
	   for(int g=0;g+j-1<i;g++)
	   {
	   	 int f1=0;
	   	for(int p=g;p<=g+j-1;p++)
	   	{
	   		if(s[p-g]<a[p]) {f1=1;break;};
	   		if(s[p-g]>a[p])  {f--;f1=1;break;}
	   	}
	   	if(f1==0) if(j<n) f--; 
	   }
   if(f==0) 
   {
   	   for(int j=0;j<i;j++)
   	      cout<<a[j];cout<<endl;
   	  flag=1;
   	   
   }
}
void ss(int i,int k)
{
    if(flag==1) return ;
    if(k>=i) {sss();return ;}
    for(int j=0;j<=1;j++)
    	{a[k]=j;ss(i,k+1);}
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
    	cin>>n>>k>>s1;
    	memset(a,0,sizeof(a));
    	memset(s,0,sizeof(s));
    	for(i=0;i<n;i++)
    		if(s1[i]=='1') s[i]=1;
    	if(c==1||c==2||c==3){
    	for(i=n;i<=15;i++)
    	{
    	   flag=0;
    	   ss(i,0);
    	   if(flag==1) break;
    	}
    	if(flag==0)
    	    cout<<"Impossible"<<endl;}
    	if(c==4||c==5||c==6)
    	{
    		int l=n,r=10000,ans=0,ma=999999999;
    		while(l<=r)
    		{
    			int mid=l+r>>1;
                if(n*mid-(n*n-n)/2<=k&&k-n*mid+(n*n-n)/2<ma) ans=mid,l=mid+1,ma=k-n*mid+(n*n-n)/2;
                else r=mid-1;
    		}
    		if(ans==0) {cout<<"Impossible"<<endl;continue;}
            if(ma<n) ans--,ma=k-n*ans+(n*n-n)/2;
            cout<<ma<<"hga"<<ans;
    		
    			for(int j=1;j<=ma-n+1;j++) cout<<1;
    		for(int j=ma-n+2;j<=ans;j++) cout<<0;	cout<<ans<<endl;	
    		

    	}
    	
    }
    return 0;

}