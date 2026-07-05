#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k;
string a;
string s;
bool check(int len){
    if(a.find(s)>len+1)return 0;
    int kk=0;
    for(int i=1;i<=len;i++){
        string cnt="";
        for(int j=i;j<=len;j++){
            cnt+=a[j];
            if(cnt>=s)break;
            kk++;
        }
    }
    if(kk==k){
        for(int i=1;i<=len;i++)cout << a[i];
        cout << '\n';
        // cout << a.find(s) << '\n';
        return 1;
    }
    return 0;
}
bool dfs(int len,int now){
    if(now>len){
        // cerr << a << ' ';
        return check(len);
    }
    bool cnt=0;
    a[now]='0';
    cnt=dfs(len,now+1);
    if(cnt)return cnt;
    a[now]='1';
    return dfs(len,now+1);
}
void solve1(){
    cin >> n >> k >> s;
    int len=1;
    while(len++){
        if(len>15)break;
        a.clear();
        a.resize(len+1);
        if(dfs(len,1))return ;
    }
    cout << "Impossible\n";
}
void solve2(){
    cin >> n >> k >> s;
    if((n+2)*(n-1)/2>k){
        cout << "Impossible\n";
        return ;
    }else{
        string xx="";
        int nn=(((2*k)/(n-1))+n-2)/2;
        // cout << nn <<' ';
        for(int i=1;i<=nn;i++){
            xx+='0';
        }
        int lst=k-(2*nn-n+2)*(n-1)/2;
        if(lst){
            int a=n;
            while(a--){
                if(a==0)break;
                while(lst>=a*(a+1)/2){
                    xx+='1';
                    for(int i=1;i<=a;i++)xx+='0';
                    lst-=a*(a+1)/2;
                }
            }
        }
        string mii=xx;
        while(nn--){
            xx="";
            for(int i=1;i<=nn;i++){
                xx+='0';
            }
            int lst=k-(2*nn-n+2)*(n-1)/2;
            if(lst){
                int a=n;
                while(a--){
                    if(a==0)break;
                    while(lst>=a*(a+1)/2){
                        xx+='1';
                        for(int i=1;i<=a;i++)xx+='0';
                        lst-=a*(a+1)/2;
                    }
                }
            }
            if(xx.size()<mii.size())mii=xx;
        }
        cout << mii << '\n';
        return ;
    }
}
void solve3(){
    cin >> n >> k >> s;
    if((n+2)*(n-1)/2>k){
        cout << "Impossible\n";
        return ;
    }else{
        string xx="";
        string mii="";
        int ff;
        for(int i=1;i;i++){
            if(i*(i+1)/2+n*i>k){
                i--;
                ff=i;
                break;
                while(k>=i){
                    cout << '1';
                    k-=i;
                }
                break;
                // return ;
            }
        }
        ff++;
        while(ff--){
            for(int i=1;i<=ff;i++){
                xx+="0";
            }
            int now=k;
            now-=ff*(ff+1)/2;
            while(now>=ff){
                now-=ff;
                xx+='1';
            }
            while(now){
                
            }
        }
        cout << ' ' << k << ' ';
        cout << '\n';
        return ;
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin >> c >> t;
    while(t--){
        if(c<=3)
            solve1();
        else if(c<=6)
            solve2();
        else if(c<=9)
            solve3();
    }
    return 0;
}