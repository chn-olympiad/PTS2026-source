#include<bits/stdc++.h>
#define int long long
#define maxn 210

using namespace std;

int c,t;
int n,k;
string s;
int sum[maxn];

void init(){
    for(int i=1;i<=200;i++) sum[i]=sum[i-1]+i;
}

void solve456(){
    init();
    while(t--){
        cin>>n>>k;
        cin>>s;
        int fenzi=2*k+n*n-3*n+2;
        int fenmu=2*n-2;
        if(fenzi<0 || fenmu<=0 || fenzi/fenmu<n) cout<<"Impossible\n";
        else{
            int num=fenzi/fenmu;
            if(fenzi%fenmu==0){
                for(int i=1;i<=num;i++) cout<<"0";
                cout<<"\n";
            }
            else{
                int yizhi=(num+num-n+2)*(n-1)/2;
                int shengyu=k-yizhi;
                // cout<<num<<" "<<shengyu<<"\n";;
                for(int i=1;i<=num;i++) cout<<"0";
                int tot=n;
                while(shengyu){
                    while(sum[tot]>shengyu && tot>=1) tot--;
                    cout<<"1";
                    for(int i=1;i<=tot;i++) cout<<"0";
                    shengyu-=sum[tot];
                }
                cout<<"\n";
            }
        }
    }
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    if(c==4 || c==5 || c==6) solve456();
    return 0;
}
/*
mo ka chuan (string)
[ti mu bei jing]
xiao mo ka shi ge tian cai,you qi zai zi fu chuan li lun fang mian you zhe yi yu chang ren de tian fu.wei le zan song ta de cai hua,ren men chang chang jiang na xie man zu te ding you mei xing zhi de zi fu chuan min ming wei "mo ka chuan".
*/