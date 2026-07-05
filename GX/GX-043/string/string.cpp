#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#include<string>
#define int long long
using namespace std;
int c,T;
int n,k;
int l1,l2;
string ch;
int flag;
bool ok1(int p,int q)
{
    if (p<n-1) return false;
    int cnt1=0;
    for (int i=1;i<=n-1;i++)
    {
       cnt1=(n-i-1)*i+(1+i)*i/2;
       if (p==cnt1)
       {
         l1=i;
         return true;
       }
    }  
    if (p<(n-1)*n/2)
      return false;
    p-=(n-1)*n/2;
    for (int i=1;i<=n-1;i++)
    {
       cnt1=(n-i-1)*i+(1+i)*i/2;
       if (p==cnt1)
       {
         l1=i,l2=n/2;
         return true;
       }
       else if ((cnt1-p)%2==1)
       {
           int t=(cnt1-p)/2;
           l1=i,l2=i+n-2-t;
           return true;
       }
    }
    return false;  
}
bool ok(string ch1)
{
    int len=ch1.size()-1;
    int ans=0,flag1=0;
    for (int l=0;l<=len;l++)
      for (int r=l;r<=len;r++)
      {
         string c=ch1.substr(l,r-l+1);
         if (c<ch) ans++; 
         else if (c==ch) flag1=1;
      }   
    return ans==k && flag1==1;
}
void dfs(int d,int x,string ch1)
{
   if (d>x)
   {
      if (ok(ch1) && flag==0)
        cout<<ch1<<endl,flag=1;
      return ;
   }
   dfs(d+1,x,ch1+'0');
   dfs(d+1,x,ch1+'1');
}
signed main()
{
   freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
   cin>>c>>T;
   for (int ii=1;ii<=T;ii++)
   {
      scanf("%lld%lld",&n,&k);
      cin>>ch;
      if (c>=4 && c<=6)
      {
         if (n*(n+1)/2>k)
         {
            cout<<"Impossible"<<endl;
            continue;
         }
         else if (n*(n+1)/2==k)
         {
            cout<<ch<<endl;
            continue;
         }
         int l=0,r=999999999;
         int x=0;
         while (l<=r)
         {
            int mid=(l+r)/2;
            if ((2*mid-n+2)*(n-1)>=2*k)
            {
               x=mid;
               r=mid-1;
            }
            else 
               l=mid+1;
         }
         int num=(2*x-n+2)*(n-1)/2;
         if (num==k)
         {
            for (int i=1;i<=x;i++)
               cout<<0; 
            cout<<endl;
         }   
         else 
         {
            num-=k;
            int cnt=0;
            while (!ok1(num,x) && cnt<=5)
            {
               cnt++;
               num+=(n-1);
               x++;
            }
            for (int i=1;i<=x;i++)
            {
               if ((long long)i==l1 || (long long)i==l2)
                   cout<<1;
               else 
                   cout<<0;
            }
            cout<<endl;
         }
      }
      else if (c>=1 && c<=3)
      {
         for (int i=1;i<=15;i++)
         {
           flag=0;
           dfs(1,i,"");
           if (flag==1)
             break;
         }
         if (flag==0)
             cout<<"Impossible"<<endl;
      }
   }
   return 0;
}
