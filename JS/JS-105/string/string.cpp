#include<bits/stdc++.h>
using namespace std;
int awa[15]={0,1,3,6,10,15,21,28,36,45};
string s,t;
int n,k;
void solve2(){
    cin>>n>>k>>s;
    if(n==1){
        if(k==0) cout<<0<<'\n';
        else cout<<"Impossible"<<'\n';
        return;
    }
    for(int m = n;;m++){
        int tmp = (2*m-n+2)*(n-1)/2;
        if(tmp == k){
            for(int i = 1;i <= m;i++) cout<<0;
            cout<<'\n';
            return;
        }
        if(tmp > k){
            if(m == n){
                cout<<"Impossible"<<'\n';
                return;
            }
            m--;
            for(int i = 1;i <= m;i++) cout<<0;
            tmp = (2*m-n+2)*(n-1)/2;
            tmp = k-tmp;
            for(int i = 9;i >= 1;i--){
                while(tmp >= awa[i]){
                    tmp -= awa[i];
                    cout<<1;
                    for(int j = 1;j <= i;j++) cout<<0;
                }
            }
            cout<<'\n';
            break;
        }
    }

}
void solve1(){
    cin>>n>>k>>s;
    for(int m = n;m <= 15;m++){
        for(int w = 0;w < (1<<m);w++){
            t = "";
            for(int i = 1;i <= m;i++){
                //t[i-1] = ((w>>m-i)&1)+'0';
                t += (char)(((w&(1<<(m-i)))>0)+'0');
            }
            int flag = 0;
            for(int l = 1;l <= m;l++){
                int r = l+n-1;
                if(r > m) break;
                string tmp = t.substr(l-1,n);
                if(tmp == s) flag = 1;
            }
            if(flag == 0) continue;
            int cnt = 0;
            for(int len = 1;len <= m;len++){
                for(int l = 1;l <= m;l++){
                    int r = l+len-1;
                    if(r > m) break;
                    string tmp = t.substr(l-1,len);
                    cnt += (tmp<s);
                }
            }
            if(cnt == k){
                cout<<t<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible"<<'\n';
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;cin>>c>>T;
    while(T--){
        if(c <= 3) solve1();
        if(c>=4 && c<=6) solve2();

    }
    return 0;
}
