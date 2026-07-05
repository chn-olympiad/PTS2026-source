#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int mx=31000;
int vis[mx];
int pl[mx];
int me[510][510];
vector<int> a;
int flag;
int zy[mx];
int ccc;
int checkk(int tt)
{
    for(int i=0;i<=tt;i++)
    {
        zy[i]=0;
    }
    for(int i=0;i<=tt;i++)
    {
        for(int po=0;po<=tt;po++) zy[po]=0;
        for(int j=i;j<=tt;j++)
        {
            zy[pl[j]]++;
            int zz=0;
            while(zy[zz]!=0) zz++;
            if(zz!=me[i][j]) 
            {
                // for(int pos=0;pos<=tt;pos++) cout<<pl[pos]<<' ';cout<<endl;
                // cout<<i<<' '<<j<<' '<<zz<<' '<<me[i][j]<<endl;
                return 0;
            }
        }
    }
    return 1;
}
void ddfs(int k,int tot)
{
    if(flag) return ;
    if(k==tot-1)
    {
        if(checkk(tot)) 
        {
        // for(int i=0;i<=tot;i++) cout<<pl[i]<<' ';cout<<endl;
            flag=1;
            for(int i=0;i<=tot;i++)
            a.push_back(pl[i]);
            // cout<<"tag"<<endl;
            // for(auto i=0;i<a.size();i++)
            // {
            //     cout<<a[i]<<' ';
            // }cout<<endl;
        }
        return ;
    }
    if(flag) return ;
    for(int i=0;i<=tot;i++)
    {
        if(!vis[i])
        {
            pl[k+1]=i;
            vis[i]=1;
            ddfs(k+1,tot);
            vis[i]=0;
        }
    }
}
int ffind(int x,int l,int r)
{
    // cout<<l<<' '<<r<<endl;
    if(l==r) {
        pl[l]=x;
        return l;
    }
    int mid=(l+r)/2;
    if(query(l,mid)!=x)
    {
        // cout<<"?????f\n";
    return ffind(x,l,(l+r)/2);
    }
    else
    return ffind(x,(l+r)/2+1,r);
}
void init(int c, int t) {
    ccc=c;
    return;
}
vector<int> perm(int n) 
{
    a.clear();
    if(n<=10)
    {
        // a[0]=query(1,9);
        // a[9]=query(0,8);
        for(int i=0;i<n;i++) vis[i]=0;
        memset(me,0,sizeof(me));
        pl[0]=query(1,n-1);
        pl[n-1]=query(0,n-2);
        vis[pl[n-1]]=1,vis[pl[0]]=1;
        flag=0;
        for(int i=0;i<n;i++)
        {
            for(int j=i;j<n;j++)
            {
                me[i][j]=query(i,j);
                // cout<<i<<' '<<j<<' '<<me[i][j];
            }
        }
        ddfs(0,n-1);
        return a;
    }
    else if(ccc==11||ccc==12)
    {
        int pos1=0,pos2=n-1;
        int minn=n;
        int ccnt=n;
        while(pos1<pos2)
        {
            if(pos1>=pos2) break;
            // cout<<pos1<<' '<<pos2<<endl;
            if(pos1<pos2)
            {
                // cout<<pos1<<' '<<pos2<<endl;
            pl[pos1]=query(pos1+1,pos2);
            // cout<<"SM\n";
            pl[pos2]=query(pos1,pos2-1);
            // cout<<"SNM\n";
            ccnt-=2;
            }
            if(pos1>=pos2) break;
            if(pl[pos1]==minn-1)
            {
                while(pl[pos1]>pl[pos2]+1)
                {
                    pl[pos1+1]=pl[pos1]-1;
                    pos1++;
                    ccnt--;
                }
                minn=pl[pos2];
            }
            if(pos1>=pos2) break;
            else if(pl[pos2]==minn-1)
            {
                while(pl[pos2]>pl[pos1]+1)
                {
                    pl[pos2-1]=pl[pos2]-1;
                    pos2--;
                    ccnt--;
                }
                minn=pl[pos1];
            }
            pos1++,pos2--;
            // int ccnt=0;
            // for(int i=0;i<n;i++) if(pl[i]==0) ccnt++;
            if(ccnt==0||ccnt==1)
            {
                for(int i=0;i<n;i++) a.push_back(pl[i]);
                return a;
            }
            if(pos1>=pos2) break;
        // for(int i=0;i<n;i++) cout<<pl[i]<<' ';cout<<endl;
        // cout<<ccnt<<endl;
        }
    }
    // else
    // return a;
    else
    {
        for(int i=0;i<n;i++) pl[i]=-1;
        // cout<<"DEBUG";
        int p1=0,p2=0;
        // cout<<"?";
        // cout<<n-1<<endl;
        p1=ffind(0,0,n-1);
        p2=p1;
        // cout<<"DEBUG\n";
        // cout<<p1<<endl;
        for(int i=1;i<n-1;i++)
        {
            // cout<<p1<<' '<<p2<<' ';
            // cout<<i<<' ';
            if(query(p1,p2)>i)
            {
                // cout<<"?\n";
                for(int pos=p1+1;pos<=p2-1;pos++)
                {
                    if(pl[pos]==-1) 
                    {
                        pl[pos]=i;
                // cout<<"?"<<pos<<endl;
                        break;
                    }
                }
                continue;
            }
            if(query(0,p2)!=i)
            {
                // cout<<"??\n";
                // ffind(i,0,p1-1);
                // cout<<"FUCK:"<<query(0,p2)<<endl;
                // cout<<"D1\n";
                int l=0,r=p1-1;
                while(l<r)
                {
                    // cout<<l<<' '<<r<<endl;
                    if(r==l+1)
                    {
                        if(query(r,p2)!=i) l=l+1;
                        break; 
                    }
                    // if(l==6&&r==7) break;
                    int mid=(l+r)/2;
                    // cout<<query(mid,p2)<<' '<<i<<endl;
                    if(query(mid,p2)==i) r=mid-1;
                    else l=mid;
                }
                pl[l]=i;
                p1=l;
                // cout<<"??"<<l<<endl;
                // cout<<"FINISHED:"<<i<<endl;
                continue;
            }
            else
            {
                // cout<<"D2\n";
                int l=p2+1,r=n-1;
                // cout<<"???\n";
                while(l<r)
                {
                    // cout<<l<<' '<<r<<endl;
                    if(r==l+1)
                    {
                        if(query(p1,l)!=i) r--;
                        break;
                    }
                    int mid=(l+r)/2;
                    if(query(p1,mid)==i) l=mid+1;
                    else r=mid;
                }
                pl[r]=i;
                // cout<<"???"<<r<<endl;
                p2=r;
                // cout<<"FINISHED:"<<i<<endl;
                continue;
            }
            // cout<<i<<' ';
            // break;
        }
        for(int i=1;i<n;i++) if(pl[i]==-1) pl[i]=n-1;
        // cout<<endl;
        // for(int i=0;i<n;i++) cout<<pl[i]<<' ';cout<<endl;
        for(int i=0;i<n;i++) a.push_back(pl[i]);
        return a;

    }
    return a;
}
