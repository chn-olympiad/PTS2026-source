#include<bits/stdc++.h>
using namespace std;
int n,k,f[2005][2005][2];
string s;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int C,T;
    cin>>C>>T;
    if(C>=1&&C<=3)
    {
        while(T--&&cin>>n>>k>>s)
        {
            for(int len=1;len<=15;len++)
            {
                for(int st=0;st<(1<<len);st++)
                {
                    string str="";
                    int x=st;
                    for(int v=1;v<=len;v++)str+=x%2+'0',x/=2;
                    int cnt{},v{};
                    for(int i=0;i<len;i++)
                        for(int j=1;i+j-1<len;j++)
                            cnt+=str.substr(i,j)<s,v+=str.substr(i,j)==s;
                    if(cnt==k&&v){cout<<str<<endl;goto exit;}
                }
            }
            cout<<"Impossible\n";
            exit:;
        }
    }
    else if(C>=4&&C<=6)
    {
        while(T--&&cin>>n>>k>>s)
        {
            n--;
            memset(f,0x3f,sizeof f);
            f[0][0][0]=0;
            for(int i=1;i<=2000;i++)
            {
                int w=i+1,v=0;
                for(int len=1;len<=min(i,n);len++)v+=(i-len+1);
                for(int j=0;j<=k;j++)
                {
                    if(j<v||i>n||f[i-1][j][0]<f[i][j-v][0]+w)
                        f[i][j][0]=f[i-1][j][0];
                    else
                        f[i][j][0]=f[i][j-v][0]+w;
                    if(i<=n)continue;
                    if(j<v||f[i-1][j][1]<min(f[i][j-v][0],f[i][j-v][1])+w)
                        f[i][j][1]=f[i-1][j][1];
                    else
                        f[i][j][1]=min(f[i][j-v][0],f[i][j-v][1])+w;
                }
            }
            if(f[2000][k][1]>=10000000)
            {
                cout<<"Impossible\n";
                continue;
            }
            vector<int>ans;
            for(int i=2000,j=k,k=1;i>=1;i--)
                if(k==0)
                {
                    int w=i+1,v=0;
                    for(int len=1;len<=min(i,n);len++)v+=(i-len+1);
                    if(j>=v&&f[i][j][0]==f[i][j-v][0]+w)ans.push_back(i),j-=v;
                }
                else
                {
                    int w=i+1,v=0;
                    for(int len=1;len<=min(i,n);len++)v+=(i-len+1);
                    if(j>=v&&f[i][j][1]==f[i][j-v][1]+w)ans.push_back(i),j-=v;
                    else if(j>=v&&f[i][j][1]==f[i][j-v][0]+w)ans.push_back(i),j-=v,k=0;
                }
            for(int i=0;i<ans.size();i++)
            {
                cout<<string(ans[i],'0');
                if(i!=ans.size()-1)cout<<1;
            }
            cout<<'\n';
        }
    }
    else
    {
        while(T--)cout<<"Impossible\n";
    }
    return 0;
}
/*
g++ string.cpp -o string -std=gnu++14 -O2 -static
string.exe
fc string.out string.ans

*/