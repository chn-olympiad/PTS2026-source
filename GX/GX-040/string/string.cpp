#include<bits/stdc++.h>
using namespace std;
int c,T;
queue<int>q;
string s;
int a[200],com[200];
int n,k;
int flag=0;
int check(int l,int r)
{
    for(int i=l;i<=min(r,l+n-1);i++)
    {
        if(a[i]>com[i-l+1]) return 0;
        if(a[i]<com[i-l+1]) return 1;
    }
    if(r<l+n-1)
        return 1;
    else return 0;
}
int findd(int len)
{
    int ans=0;
    for(int i=1;i<=len;i++)//long
    {
        for(int j=1;j<=len-i+1;j++)//where
            if(check(j,j+i-1)==1)   ans++;
    }
    //cout<<"ans="<<ans<<endl;
    return ans;
}
void build(int start,int now,int len)
{
    //cout<<now<<endl;
    if(flag==1) return ;
    if(now+1==start)  now+=n;
    if(now==len)
    {
       // for(int i=1;i<=len;i++) cout<<a[i];
       // cout<<endl;
        if(findd(len)==k)
        {
            for(int i=1;i<=len;i++) cout<<a[i];
            cout<<endl;
            flag=1;
        }
       // cout<<flag<<endl;
        return ;
    }
    now++;
    a[now]=1;
    build(start,now,len);
    a[now]=0;
    build(start,now,len);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    if(c>=4&&c<=6)
    {
          for(int u=1;u<=T;u++)
    {
        while(!q.empty())   q.pop();
        int n=0,k=0;
        int ans[2010]={0};
        cin>>n>>k;
        cin>>s;
        int t=k;
        for(int i=1;i<=n;i++)
        {
            ans[i]=(i+1)*i/2;
        }
        ans[n]--;
        while(ans[t]<=k)
        {
            t++;
            ans[t]=ans[t-1]+n-1;
        }
        //cout<<t;
       // cout<<ans[334]<<" "<<ans[4]<<" "<<ans[1]<<endl;
       /* for(int i=t;i>=1;i--)
        {
            cout<<i<<" "<<k-ans[i]<<endl;
            if(k-ans[i]>=0) {k-=ans[i];cout<<i<<" ";q.push(i);}
            if(k==0)    break;
        }*/
        int ktest=k;
        int flag=0;
        for(int i=t;i>=1;i--)
        {
            ktest=k;
            if(ktest-ans[i]>=0)  {ktest-=ans[i];q.push(i);}
            else    continue;
            //cout<<i<<endl;
            int itest=i;
            while(ktest!=0&&itest>1)
            {
                int l=1,r=itest;
                while(l<r)
                {
                    int mid=(l+r)/2;
                    if(ans[mid]<=ktest) l=mid+1;
                    else    r=mid;
                }
                ktest-=ans[l-1];itest=l-1;
                q.push(itest);
               // cout<<itest<<" "<<ktest<<endl;
                if(ktest==0){k=0;flag=1;}
            }
            //cout<<k<<" "<<flag<<endl;
            if(flag==1) break;
            while(!q.empty())   q.pop();
        }
        if(k!=0)
            cout<<"Impossible"<<endl;
        else
        {
            while(!q.empty())
            {
                int lennow=q.front();q.pop();
                //cout<<lennow<<endl;
                for(int i=1;i<=lennow;i++)
                {
                    cout<<"0";
                }
                if(!q.empty())  cout<<"1";
            }

        }
        cout<<endl;
    }
    }
    else
    {
        for(int u=1;u<=T;u++)
        {
            flag=0;
            n=0;k=0;
            cin>>n>>k;
            cin>>s;
            for(int i=0;i<n;i++) {com[i+1]=s[i]-'0';a[i]=com[i];}
            if(findd(n)>k)   {cout<<"Impossible"<<endl;continue;}
            if(findd(n)==k)  {cout<<s<<endl;continue;}
            for(int len=n+1;len<=15;len++)//long
            {
                for(int i=1;i<=len-n+1;i++)//where
                {
                //    cout<<i<<endl;
                    for(int j=1;j<=15;j++)  a[j]=0;
                    for(int j=i;j<=i+n-1;j++)   a[j]=com[j-i+1];
                    flag=0;
                    build(i,0,len);
                    if(flag==1) break;
                }
                if(flag==1) break;
                if(len>6)   break;
            }
            if(flag==0) cout<<"Impossible"<<endl;
        }
    }
    return 0;
}
