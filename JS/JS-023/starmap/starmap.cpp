#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define mp make_pair
#define ll long long
#define pii pr<int,int>
#define piii pr<int,pii>
#include"starmap.h"
using namespace std;
void init(int c,int t)
{
}
bool h[502][502];
int n,k;
int cnt,al,p;
bool vd[502][502];
bool cg[502];
void flip(vector<int> v,bool di=0,bool inv=0,bool ed=0)
{
//    cout<<"Fli "<<di<<inv<<ed<<endl;
//    for(int i:v) cout<<i<<' ';
//    cout<<endl;
    assert(v.size()==k);
    if(inv)
    {
        for(int i=0;i<n;i++) cg[i]=1;
        for(int i:v) cg[i]=0;
        v.clear();
        for(int i=0;i<n;i++) if(cg[i]) v.push_back(i);
    }
    if(di)
    {
        for(int i:v) for(int j:v) if(i!=j) h[i][j]=!h[i][j];
    }
    if(inv) k=n-k;
    if((k==2||k==n-2)&&!ed)
    {
        if(k==2)
        {
            if(v[0]>v[1]) swap(v[0],v[1]);
            vd[v[0]][v[1]]^=1;
        }
        else
        {
            for(int i=0;i<n;i++) cg[i]=1;
            for(int i:v) cg[i]=0;
            int fa=-1,fb;
            for(int i=0;i<n;i++) if(cg[i])
            {
                if(fa==-1) fa=i;
                else
                {
                    fb=i;
                    break;
                }
            }
//            cout<<"G "<<fa<<' '<<fb<<endl;
            vd[fa][fb]^=1;
        }
        if(inv) k=n-k;
        return;
    }
    if(inv) k=n-k;
    cnt++;
    if(cnt==al+1)
    {
        cerr<<"Oh no exceed n choose 2"<<endl;
    }
    if(cnt==p+1)
    {
        cerr<<"Oh no exceed limit p !"<<endl;
    }
    if(cnt>p) return;
    for(int&i:v) i++;
    invert(v);
}
void flip(int x,int y,vector<int>&v)
{
    assert(v.size()==k-1);
    for(int i:v)
    {
        assert(i!=x);
        assert(i!=y);
        h[i][x]=!h[i][x];
        h[i][y]=!h[i][y];
        h[x][i]=!h[x][i];
        h[y][i]=!h[y][i];
    }
    v.push_back(x);
    flip(v);
    v.pop_back();
    v.push_back(y);
    flip(v);
    v.pop_back();
}
void fli(int x,int y,vector<int> v)
{
//    cerr<<"Fli "<<x<<' '<<y<<endl;
//    for(int i:v) cerr<<i<<' ';
//    cerr<<endl;
    assert(v.size()%2==0);
    assert(v.size()<=(k-1)*2);
    assert(v.size()<=(n-k-1)*2);
    for(int i=0;i<n;i++) cg[i]=1;
    for(int i:v) cg[i]=0;
    cg[x]=0;
    cg[y]=0;
    vector<int> tp;
    int ck=v.size()/2;
    for(int i=0;i<n;i++)
    {
        if(tp.size()+ck==k-1) break;
        if(cg[i]) tp.push_back(i);
    }
    for(int i=0;i<ck;i++) tp.push_back(v.back()),v.pop_back();
    flip(x,y,tp);
    for(int i=0;i<ck;i++) tp.pop_back();
    for(int i=0;i<ck;i++) tp.push_back(v.back()),v.pop_back();
    flip(x,y,tp);
}
void giv(int x)
{
    pii mi=mp(1145,-1);
    for(int i=x+1;i<n;i++) if(!h[x][i])
    {
        int fc=0;
        for(int j=x+1;j<n;j++) if(h[x][j]) fc+=h[i][j];
        mi=min(mi,mp(-fc,i));
    }
//    cerr<<"Giv "<<x<<' '<<mi.s<<endl;
    vector<int> tp;
    int am=min((k-1)*2,(n-k-1)*2);
    if(mi.s==-1)
    {
        for(int i=1;i<=am;i++) tp.push_back(x+i);
        while(tp.back()>=n-1) tp.pop_back();
        if(tp.size()%2) tp.pop_back();
        fli(x,x+tp.size()+1,tp);
        for(int i=x+1;i<n;i++) if(!h[x][i])
        {
            int fc=0;
            for(int j=x+1;j<n;j++) if(h[x][j]) fc+=h[i][j];
            mi=min(mi,mp(-fc,i));
        }
    }
//    cerr<<"Give "<<x<<' '<<mi.s<<endl;
    vector<int> cb;
    for(int i=x+1;i<n;i++) if(h[x][i]) cb.push_back(i);
    while(cb.size()>am)
    {
        tp.clear();
        for(int i=0;i<am;i++) tp.push_back(cb.back()),cb.pop_back();
        fli(x,mi.s,tp);
    }
    if(cb.size()) fli(x,mi.s,cb);
}
void starmap(int N,int m,int K,int P,vector<int> u,vector<int> v)
{
    n=N;
    k=K;
    p=P;
    cnt=0;
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) h[i][j]=1,vd[i][j]=0;
    for(int i=0;i<m;i++)
    {
        u[i]--;
        v[i]--;
        h[u[i]][v[i]]=0;
        h[v[i]][u[i]]=0;
    }
    int cd=0,ca=0,cr;
    vector<int> tp,cb;
    for(int i=0;i<n;i++)
    {
        cr=0;
        for(int j=0;j<n;j++) cr+=h[i][j];
        cd+=cr;
        if(cr%2) ca++,cb.push_back(i);
    }
    cd/=2;
    cd%=2;
    al=n*(n-1)/2;
    cerr<<"T "<<n<<' '<<m<<"  "<<k<<' '<<ca<<' '<<cd<<endl;
    for(int i=0;i<k;i++) tp.push_back(i);
    if(k%4==2)
    {
        report(al);
        if(cd) flip(tp,1);
        cb.clear();
        ca=0;
        for(int i=0;i<n;i++)
        {
            cr=0;
            for(int j=0;j<n;j++) cr+=h[i][j];
            if(cr%2) ca++,cb.push_back(i);
        }
        bool inv=0;
        if(k*2>n) k=n-k,inv=1;
//        cerr<<"Cr "<<cb.size()<<' '<<k<<endl;
        while(cb.size()>=k*2)
        {
            tp.clear();
            for(int i=0;i<k;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
            tp.clear();
            for(int i=0;i<k;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
        }
        if(cb.size())
        {
            int ck=cb.size()/2;
            for(int i=0;i<n;i++) cg[i]=1;
            for(int i:cb) cg[i]=0;
            tp.clear();
            for(int i=0;i<n;i++)
            {
                if(cg[i]) tp.push_back(i);
                if(tp.size()+ck==k) break;
            }
//            cerr<<"O "<<tp.size()<<' '<<ck<<' '<<k<<endl;
            for(int i=0;i<ck;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
            for(int i=0;i<ck;i++) tp.pop_back();
            for(int i=0;i<ck;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
        }
        if(inv) k=n-k;
//        for(int i=0;i<n;i++)
//        {
//            for(int j=0;j<n;j++) cout<<h[i][j];
//            cout<<endl;
//        }
//        for(int i=0;i<n;i++)
//        {
//            for(int j=0;j<n;j++) cout<<vd[i][j];
//            cout<<endl;
//        }
    }
    else if(k%4==3)
    {
        report(al-ca/2);
        if((cd+ca/2)%2) flip(tp,1);
        for(int i=0;i<ca;i+=2)
        {
            h[cb[i]][cb[i+1]]^=1;
            h[cb[i+1]][cb[i]]^=1;
        }
    }
    else if(k%4==0)
    {
        report(al-cd);
        if(cd)
        {
            h[0][1]=!h[0][1];
            h[1][0]=!h[1][0];
        }
        cb.clear();
        ca=0;
        for(int i=0;i<n;i++)
        {
            cr=0;
            for(int j=0;j<n;j++) cr+=h[i][j];
            if(cr%2) ca++,cb.push_back(i);
        }
        bool inv=0;
        if(k*2>n) k=n-k,inv=1;
//        cerr<<"Cr "<<cb.size()<<endl;
        while(cb.size()>=k*2)
        {
            tp.clear();
            for(int i=0;i<k;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
            tp.clear();
            for(int i=0;i<k;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
        }
        if(cb.size())
        {
            int ck=cb.size()/2;
            for(int i=0;i<n;i++) cg[i]=1;
            for(int i:cb) cg[i]=0;
            tp.clear();
            for(int i=0;i<n;i++)
            {
                if(cg[i]) tp.push_back(i);
                if(tp.size()+ck==k) break;
            }
//            cerr<<"O "<<tp.size()<<' '<<ck<<' '<<k<<endl;
            for(int i=0;i<ck;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
            for(int i=0;i<ck;i++) tp.pop_back();
            for(int i=0;i<ck;i++) tp.push_back(cb.back()),cb.pop_back();
            flip(tp,1,inv);
        }
        if(inv) k=n-k;
    }
    else
    {
        vector<int> g;
        if(cb.empty())
        {
            g.push_back(0);
            g.push_back(1);
        }
        else
        {
            g.push_back(cb[0]);
            g.push_back(cb[1]);
        }
        if(g[0]!=0) g.push_back(0);
        else if(g[1]!=1) g.push_back(1);
        else g.push_back(2);
        if(ca==0)
        {
            report(al-cd*3);
        }
        else
        {
            cd=(cd+ca/2)%2;
            report(al-ca/2-cd);
        }
//        cerr<<"Wf "<<ca<<' '<<cd<<endl;
//        for(int i:g) cerr<<i<<' ';
//        cerr<<endl;
        if(cd) for(int i:g) for(int j:g) if(i!=j) h[i][j]=!h[i][j];
        for(int i=0;i<ca;i+=2)
        {
            h[cb[i]][cb[i+1]]^=1;
            h[cb[i+1]][cb[i]]^=1;
        }
    }
    cb.clear();
    ca=0;
    cd=0;
    for(int i=0;i<n;i++)
    {
        cr=0;
        for(int j=0;j<n;j++) cr+=h[i][j];
        cd+=cr;
        if(cr%2) ca++,cb.push_back(i);
    }
    cd/=2;
    assert(cd%2==0);
    assert(ca==0);
    if(k==2||k==n-2)
    {
        for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) vd[i][j]^=h[i][j],h[i][j]=0,h[j][i]=0;
    }
    else for(int i=0;i<=n-4;i++) giv(i);
//        for(int i=0;i<n;i++)
//        {
//            for(int j=0;j<n;j++) cout<<h[i][j];
//            cout<<endl;
//        }
//        for(int i=0;i<n;i++)
//        {
//            for(int j=0;j<n;j++) cout<<vd[i][j];
//            cout<<endl;
//        }
    if(k==2||k==n-2)
    {
        bool inv=0;
        if(k==n-2&&n>4) inv=1,k=2;
        for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(vd[i][j])
        {
            tp.clear();
            tp.push_back(i);
            tp.push_back(j);
            flip(tp,0,inv,1);
        }
    }
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) assert(!h[i][j]);
    cerr<<"Used: "<<cnt<<endl;
}
