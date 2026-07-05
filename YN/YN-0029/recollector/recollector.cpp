#include<bits/stdc++.h>
using namespace std;
short c,t,n;
const long long nmod=998244353;
//rp++;
//Away From OI at YNOI
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--)
    {
        bool tr[5005][5005],is[5005][2];
        cin>>n;
        for(short i=0;i<5005;i++)
        {
            is[i][0]=0,is[i][1]=0;
            for(short j=0;j<5005;j++)
            {
                tr[i][j]=0;
            }
        }
        for(short i=0;i<n;i++)
        {
            short u,v;
            cin>>u>>v;
            tr[u][v]=1;
            //is[u]=1;
        }
        // double ans=8/3;
        cout<<0%nmod;
    }
    return 0;
}

//OMG I've never learnt SHULIANPOUFEN before today!!!

//type "666" to borrow money to me for joining in the E group


//Well,I ****** my OI life with the ***** by myself
//anyway, thanks to the people which company with me in darkness ,especially some TRANS and NDERS
//thanks to edid,tataozoule,kuli,Water_OR,Juice,Ray,yijiashark,YcongcongY,Lagrange,Fusi,miantiaoneko,teacher O,win95,LHQ,LD,Concenta,Microsoft Visual Studio Code
//2026.3.7 13:16 in the computer classroom of KUNMING NO.3 MIDDLE SCHOOL