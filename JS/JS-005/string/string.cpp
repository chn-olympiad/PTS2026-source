//ma le, zhi jie zai kmp zi dong ji shang pao dp jiu dui le
//wo za quan ba shi jian lang fei le a???????
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
int caso,cas,n,k;
string s;
int get(string s,string t){
    int cnt=0,fl=0;
    for(int i=0;i<(int)s.size();i++){
        string tmp="";
        for(int j=i;j<(int)s.size();j++){
            tmp+=s[j];
            if(tmp<t)cnt++;
            else if(tmp==t){fl=1;break;}
            else break;
        }
    }
    if(!fl)return -1;
    return cnt;
}
void solve1(){
    for(int c=1;c<=15;c++){
        for(int msk=0;msk<(1<<c);msk++){
            string tmp="";
            for(int i=0;i<c;i++)
                if(msk>>i&1)tmp+='1';else tmp+='0';
            if(get(tmp,s)==k)return cout<<tmp<<endl,void();
        }
    }
    cout<<"Impossible\n";
}
int f[3009],lst[3009];
void print(int x){
    if(!x)return ;
    cout<<1;for(int i=0;i<lst[x];i++)cout<<0;
    print(x-lst[x]*(lst[x]+1)/2);
}
void solve2(){
    if(n==1)return cout<<"Impossible\n",void();
    if(k<n*(n+1)/2-1)return cout<<"Impossible\n",void();
    k-=n*(n+1)/2-1;
    memset(f,0x3f,sizeof(f));
    memset(lst,0,sizeof(lst));
    f[0]=0;
    for(int i=1;i<=k;i++)
        for(int j=1;j*(j+1)/2<=i&&j<n;j++)
            if(f[i-j*(j+1)/2]+1+j<f[i])
                f[i]=f[i-j*(j+1)/2]+1+j,lst[i]=j;
    array<int,2> mn={0x3f3f3f3f,-1};
    for(int i=n;k-(i-n)*(n-1)>=0;i++)
        mn=min(mn,array<int,2>{i+f[k-(i-n)*(n-1)],i});
    for(int i=0;i<mn[1];i++)cout<<0;
    print(k-(mn[1]-n)*(n-1));
    cout<<endl;
}
bool ok[3009][3009],tres[3009];
int clst[3009][3009];
void print2(int x,int y){
    if(x<=0)return ;
    assert(ok[x][y]);
    int ls=clst[x][y];
    for(int i=x;i>x-ls;i--)tres[i]=1;
    tres[x-ls]=0;
    if(!ls)return print2(x-1,y);
    print2(x-ls-1,y-(x-n+1+(x-n+1-(ls-n+1)+1))*(ls-n+1)/2);
}
void solve3(){
    if(k<n*(n+1)/2-1)return cout<<"Impossible\n",void();
    for(int i=n;;i++)if(i*(i+1)/2>k){
        int c=i*(i+1)/2-k;
        int p=i-n+1;
        if(p*(p+1)/2<c)return cout<<"Impossible\n",void();
        memset(clst,0,sizeof(clst));
        memset(tres,0,sizeof(tres));
        memset(ok,0,sizeof(ok));
        ok[0][0]=1;
        for(int j=1;j<=i;j++){
            if(j>=n&&(j-n+1)*(j-n+2)/2<=c)
                ok[j][(j-n+1)*(j-n+2)/2]=1,clst[j][(j-n+1)*(j-n+2)/2]=j;
            ok[j][0]=1;clst[j][0]=0;
            for(int ls=n;ls<j;ls++){
                int x=(j-n+1+(j-n+1-(ls-n+1)+1))*(ls-n+1)/2;
                for(int p=0;p+x<=c;p++)
                    if(ok[j-ls-1][p])ok[j][p+x]=1,clst[j][p+x]=ls;
            }
            for(int p=0;p<=c;p++)if(ok[j-1][p])
                ok[j][p]=1,clst[j][p]=0;
        }
        // cerr<<i<<' '<<c<<' '<<p<<endl;
        if(ok[i][c]){
            print2(i,c);
            for(int j=i;j;j--)cout<<tres[j];
            cout<<endl;
            return ;
        }else return cout<<"Impossible\n",void();
    }
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
    cin>>caso>>cas;
    while(cas--){
        cin>>n>>k>>s;
        if(caso>=1&&caso<=3)solve1();
        else if(caso>=4&&caso<=6)solve2();
        else if(caso>=7&&caso<=9)solve3();
    }
	return 0;
}