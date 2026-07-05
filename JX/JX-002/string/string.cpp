#include<bits/stdc++.h>
using namespace std;
int t,n,k,len,cnt;
bool flg,stop;
string s,a="000000000000000000000",tmp;
void dfs(int d){
    if(stop)return ;
    if(d==len){
        cnt=flg=0;
        for(int l=0;l<len;l++){
            for(int r=l;r<len;r++){
                tmp="";
                for(int i=l;i<=r;i++)tmp+=a[i];
                if(tmp<s)cnt++;
                if(tmp==s)flg=1;
            }
        }
        if(flg&&cnt==k){
            for(int i=0;i<len;i++)cout<<a[i];cout<<"\n";
            stop=1;
            return ;
        }
    }
    else{
        a[d]='0';
        dfs(d+1);
        a[d]='1';
        dfs(d+1);
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t>>t;
    while(t--){
        cin>>n>>k>>s;
        if(n>30){
            cout<<"Impossible\n";
            continue;
        }
        for(len=s.size();len<=20;len++){
            stop=0;
            dfs(0);
            if(stop)break;
        }
        if(!stop)cout<<"Impossible\n";
    }
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/