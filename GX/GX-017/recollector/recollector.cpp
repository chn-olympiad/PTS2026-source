#include<iostream>
#include<vector>
#include<cstring>
#define L long long
using namespace std;
constexpr int Mn=5e3+11,M=998244353;
L mi(L a,L b)
{
    L c=1;
    while(b)
    {
        if(b&1)(c*=a)%=M;
        (a*=a)%=M;
        b>>=1;
    }
    return c;
}
L g1[Mn][Mn],g2[Mn][Mn],z[Mn][Mn],p[Mn][Mn],g3[Mn],q[Mn],y[Mn],Y;
int n,s[Mn],D[Mn];
vector<int> c[Mn];
void dfs1(int l,int F)
{
    s[l]=D[l]=1;
    if(l!=1&&c[l].size()==1)
    {// This is a leaf
        z[l][1]=1;
    }
    int i,j,sz=0,u,S=1;
    for(auto &h:c[l])if(h!=F)
    {// Caution the index floor !
        dfs1(h,l);
        S+=s[h];
    }
    for(auto &h:c[l])if(h!=F)q[++sz]=h;
    g1[0][0]=g2[sz+1][0]=1;
    //cout<<"\n\n   l = "<<l<<'\n';
    //cout<<g2[2][0]<<"              !!!\n";
    for(u=1;u<=sz;u++)
    {
        s[l]+=s[q[u]];
        for(i=1;i<s[l];i++)
            for(j=1;j<=s[q[u]]&&j<=i;j++)
            {
                (g1[u][i]+=g1[u-1][i-j]*z[q[u]][j]%M)%=M;
               //cout<<"   i = "<<i<<"    j = "<<j<<"          have  "<<g1[u-1][i-j]*z[q[u]][j]<<'\n';
            }
       // cout<<"q = "<<q[u]<<"      ";
      //  for(i=1;i<=s[q[u]];i++)cout<<z[q[u]][i]<<' ';
       // cout<<'\n';
        //for(i=0;i<=s[l];i++)cout<<"g1( "<<u<<" , "<<i<<" ) = "<<g1[u][i]<<'\n';
    }
    s[l]=1;
    for(u=sz;u>=1;u--)
    {
        s[l]+=s[q[u]];
        for(i=1;i<s[l];i++)
            for(j=1;j<=s[q[u]]&&j<=i;j++)
                (g2[u][i]+=g2[u+1][i-j]*z[q[u]][j]%M)%=M;
      // for(i=0;i<=s[l];i++)cout<<"g2( "<<u<<" , "<<i<<" ) = "<<g2[u][i]<<'\n';
    }
    s[l]=1;
   // cout<<"g1 ( 0 , 0 ) = "<<g1[0][0]<<"    S = "<<S<<'\n';
    for(u=1;u<=sz;u++)
    {
        memset(g3,0,sizeof g3);
        //cout<<"g3[0] = "<<g3[0]<<'\n';
        for(i=0;i<=s[l];i++)
            for(j=0;j<=S-s[l]-s[q[u]];j++)
            {
                (g3[i+j]+=g1[u-1][i]*g2[u+1][j]%M)%=M;
                //cout<<" u = "<<u<<"   i = "<<i<<"         j = "<<j<<"       g1 = "<<g1[u-1][i]<<"    g2 = "<<g2[u+1][j]<<'\n';
            }
       // for(i=0;i<=s[l];i++)cout<<"g3( "<<i<<" ) = "<<g3[i]<<'\n';
     //  if(l==11)cout<<"         G2 2      =    "<<g2[2][6]<<'\n';
        s[l]+=s[q[u]];
        for(i=0;i<=S-s[q[u]];i++)
            for(j=1;j<=s[q[u]];j++)
            {
                //if(l==11&&q[u]==3)cout<<" i = "<<i<<"        j = "<<j<<"    g3 = "<<g3[i]<<"    z = "<<z[q[u]][j]<<'\n';
                (p[l][q[u]]+=g3[i]*z[q[u]][j]%M*j%M*mi(i+j,M-2)%M)%=M;
              //  if(l==10)cout<<" q = "<<q[u]<<"       i = "<<i<<"  j = "<<j<<"    g3 = "<<g3[i]<<"     z = "<<z[q[u]][j]<<'\n';
            }
        //cout<<"  l = "<<l<<"           S = "<<S<<"        s[v] = "<<s[q[u]]<<'\n';
        //cout<<"p( "<<l<<" , "<<q[u]<<" ) = "<<p[l][q[u]]<<'\n';
    }
    for(auto &h:c[l])if(h!=F)
    {
        D[l]=max(D[l],D[h]+1);
        for(i=1;i<=D[h];i++)(z[l][i+1]+=z[h][i]*p[l][h]%M)%=M;
    }
    //if(l==4)cout<<"   Z   =    "<<z[l][6]<<'\n';
   // for(i=1;i<=D[l];i++)cout<<"z( "<<l<<" , "<<i<<" ) = "<<z[l][i]<<'\n';
    for(i=0;i<=sz+1;i++)for(j=0;j<=S;j++)g1[i][j]=g2[i][j]=0;
}
void dfs2(int l,int F)
{
    for(auto &h:c[l])if(h!=F)
    {
        y[h]=(y[l]-p[l][h]+1LL)%M;
        dfs2(h,l);
    }
}
void C()
{
    int i,j,h;
    //     Hei ! Clear all thing !                Hear ?
    for(i=1;i<=n;i++)c[i].clear();
    memset(g1,0,sizeof g1);
    memset(g2,0,sizeof g2);
    memset(z,0,sizeof z);
    memset(p,0,sizeof p);
    memset(y,0,sizeof y);

    //   After clearing , start work .
    cin>>n;
    for(i=1;i<n;i++)
    {
        cin>>j>>h;
        c[j].push_back(h);
        c[h].push_back(j);
    }
    dfs1(1,0);



    dfs2(1,0);
    Y=0;
    for(i=1;i<=n;i++)
    {
        (y[i]+=M)%=M;
       // cout<<"y["<<i<<"] = "<<y[i]<<'\n';
        (Y+=y[i])%=M;
    }
    cout<<(Y+M)%M<<'\n';

}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int i,t;
    cin>>i>>t;
    while(t--)C();
    return 0;
}
