#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    //freopen("mm.txt","w",stdout);
    return;
}
bool g[505][505];
int dg[505],s[505],sn;
bool sv[505];
vector<int> jh,jh2;
vector<int> cc[500005];
int ccn=0;
bool canr=0;
void finvert(vector<int> x)
{
    //cout<<"do ";
    //for(int i=0;i<x.size();i++)
        //cout<<x[i]<<" ";cout<<endl;
    if(canr)
        invert(x);
    else
    {
        cc[++ccn]=x;
    }
}
void rele()
{
    canr=1;
    for(int i=1;i<=ccn;i++)
        invert(cc[i]);
}
void oper(vector<int> o)
{
    int l=o.size();
    for(int j1=0;j1<l;j1++)
    {
        for(int j2=j1+1;j2<l;j2++)
        {
            int x=o[j1],y=o[j2];
            g[x][y]=!g[x][y];
            g[y][x]=!g[y][x];
        }
    }
}
vector<int> tp;
int N,K;
void squ(int x1,int x2,int x3,int x4,bool flag)
{
    //cout<<"squ "<<x1<<' '<<x2<<' '<<x3<<' '<<x4<<' '<<flag<<"\n";
    tp.clear();
    for(int i=1;i<=N;i++)
    {
        if(i!=x1 && i!=x2 && i!=x3 && i!=x4)
        {
            tp.push_back(i);
            if(tp.size()==K-2)
                break;
        }
    }
    tp.push_back(x1);
    tp.push_back(x2);
    finvert(tp);
    tp[K-2]=x3;
    tp[K-1]=x4;
    finvert(tp);
    g[x1][x2]=!g[x1][x2];
    g[x2][x1]=!g[x2][x1];
    g[x3][x4]=!g[x3][x4];
    g[x4][x3]=!g[x4][x3];
    if(flag==0)
    {
        for(int i=0;i<K-2;i++)
        {
            int x=tp[i];
            g[x][x1]=!g[x][x1];
            g[x1][x]=!g[x1][x];
            g[x][x2]=!g[x][x2];
            g[x2][x]=!g[x2][x];
            g[x][x3]=!g[x][x3];
            g[x3][x]=!g[x3][x];
            g[x][x4]=!g[x][x4];
            g[x4][x]=!g[x4][x];
        }
        return;
    }
    tp[K-2]=x2,tp[K-1]=x3;
    finvert(tp);
    tp[K-2]=x1,tp[K-1]=x4;
    finvert(tp);
    g[x2][x3]=!g[x2][x3];
    g[x3][x2]=!g[x3][x2];
    g[x1][x4]=!g[x1][x4];
    g[x4][x1]=!g[x4][x1];
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    N=n,K=k;
    ccn=0,canr=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            g[i][j]=1;
        }
        dg[i]=n-1;
    }
    for(int i=0;i<m;i++)
    {
        g[u[i]][v[i]]=0;
        g[v[i]][u[i]]=0;
        dg[u[i]]--,dg[v[i]]--;
    }
    int tot=n*(n-1)/2-m;
    if(k%4==2)
    {
        report(n*(n-1)/2);
    }
    if(k%4==0)
    {
        if(tot%2==1)
        {
            report(n*(n-1)/2-1);
            g[1][2]=!g[1][2];
        }
        else
        {
            report(n*(n-1)/2);
        }
    }
    if(k%2==0)
    {
        sn=0;
        for(int i=1;i<=n;i++)
        {
            if(dg[i]%2==1)
            {
                s[++sn]=i;
                if(sn==4)
                {
                    squ(s[1],s[2],s[3],s[4],0);
                    sn=0;
                }
            }
        }
        if(sn==2)
        {
            if(k==2)
            {
                finvert(vector<int>{s[1],s[2]});
                g[s[1]][s[2]]=!g[s[1]][s[2]];
                g[s[2]][s[1]]=!g[s[2]][s[1]];
            }
            else
            {
                int y1=1;
                while(y1==s[1] || y1==s[2])
                    y1++;
                int y2=1;
                while(y2==y1 || y2==s[1] || y2==s[2])
                    y2++;
                int y3=1;
                while(y3==y1 || y3==y2 || y3==s[1] ||y3==s[2])
                    y3++;
                squ(s[1],y1,y2,y3,0);
                squ(s[2],y1,y2,y3,0);
            }
        }
    }
    else
    {
            int answ=n*(n-1)/2;
        if(k%4==1 && tot%2==1)
        {
            int o1=-1,o2=-1;
            for(int i=1;i<=n;i++)
            {
                if(dg[i]%2==1)
                {
                    if(o1==-1)
                        o1=i;
                    else if(o2==-1)
                        o2=i;
                }
            }
            //cout<<"oo"<<o1<<o2<<"\n";
            if(o1==-1)
            {
                g[1][2]=!g[1][2];
                g[2][1]=!g[2][1];
                dg[1]++,dg[2]++;
                o1=1,o2=2;
                answ--;
            }
            int o3=1;
            while(o3==o1 || o3==o2)
                o3++;
            g[o1][o3]=!g[o1][o3];
            g[o3][o1]=!g[o3][o1];
            g[o2][o3]=!g[o2][o3];
            g[o3][o2]=!g[o3][o2];
            dg[o1]++,dg[o2]++;
            answ-=2;
        }
        int o1=-1,o2=-1;
        for(int i=1;i<=n;i++)
        {
            if(dg[i]%2==1)
            {
                if(o1==-1)
                    o1=i;
                else
                {
                    o2=i;
                    g[o1][o2]=!g[o1][o2];
                    g[o2][o1]=!g[o2][o1];
                    dg[o1]++,dg[o2]++;
                    answ--;

                    o1=o2=-1;
                }
            }
        }
        report(answ);
    }
    tot=0;
    for(int i=1;i<=n;i++)
        dg[i]=0;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
        {
            tot+=g[i][j];
            dg[i]++,dg[j]++;
        }
    if(tot%2==1 && k%4==3)
    {
        //cout<<"dosp\n";
        jh.clear();
        for(int i=1;i<=k;i++)
            jh.push_back(i);
        finvert(jh);
        for(int i=1;i<=k;i++)
            for(int j=i+1;j<=k;j++)
        {
            g[i][j]=!g[i][j];
            g[j][i]=!g[j][i];
            dg[i]++,dg[j]++;
        }
    }
    //cout<<"tot"<<tot<<"\n";
    if(tot%2==1 && k%4==2)
    {
        //cout<<"dosp2\n";
        for(int ii=1;ii<=k+1;ii++)
        {
                jh.clear();
            for(int i=1;i<=k+1;i++)
                if(i!=ii)
                    jh.push_back(i);
            finvert(jh);
            for(int i=1;i<=k+1;i++)
                for(int j=i+1;j<=k+1;j++)
            {
                if(i==ii || j==ii)
                continue;
                g[i][j]=!g[i][j];
                g[j][i]=!g[j][i];
                dg[i]++,dg[j]++;
            }
        }
    }
    for(int i=1;i<=n;i++)
        dg[i]=0;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
        {
            tot+=g[i][j];
            dg[i]++,dg[j]++;
        }
    rele();
    for(int i=1;i<=n-3;i++)
    {
        //cout<<"www "<<i<<"\n";
        int o1=-1,o2=-1;
        for(int j=i+1;j<=n;j++)
        {
            if(g[i][j])
            {
                if(o1==-1)
                    o1=j;
                else
                {
                    o2=j;
                    int o3=i+1;
                    for(int jj=i+1;jj<=n;jj++)
                    {
                        if(jj==o1 || jj==o2)
                            continue;
                        o3=jj;
                        if(g[o1][jj] && g[o2][jj])
                        {
                            break;
                        }
                    }
                    squ(i,o1,o3,o2,1);
                    o1=o2=-1;
                }
            }
        }
    }
}
