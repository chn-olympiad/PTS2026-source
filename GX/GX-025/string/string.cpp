#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N = 1e5+7;
typedef pair<ll,ll> P;
ll read(){
    ll a = 1,ans = 0;
    char x = getchar();
    while(x < '0'||x > '9'){
        if(x == '-')a = -1;
        x = getchar();
    }
    while(x >= '0'&&x <= '9'){
        ans = ans*10+x-'0';
        x = getchar();
    }
    return ans*a;
}
ll n,k;
char s[205],tmp[205],tmp2[205];
bool yyn = 0;
void dfs(ll x,ll id){
    if(id > x){
        // bool shuchu = 0;
        // if(tmp[1] == '0'&&tmp[2] == '1'&&tmp[3] == '0'&&tmp[4] == '1'&&x == 4)shuchu = 1;
        bool qua = 0;
        for(int i = 1;i+n-1 <= x;i ++){
            bool flag = 1;
            for(int j = 1;j <= n;j ++){
                if(s[j] != tmp[i+j-1]){flag = 0;break;}
            }
            if(flag){
                qua = 1;
                break;
            }
        }
        if(!qua)return;
        ll cnt = 0;
        for(int l = 1;l <= x;l ++){
            for(int r = l;r <= x;r ++){
                ll flag = 0;
                for(int j = 1,k = l;j <= n&&k <= r;j++,k++){
                    if(s[j] > tmp[k]){flag = 1;break;}
                    else if(s[j] < tmp[k]){flag = -1;break;}
                }
                if(flag == -1)continue;
                if(flag == 0)if(r-l+1 >= n)continue;
                //if(shuchu){for(int i = l;i <=r;i ++)cout<<tmp[i];cout<<endl;}
                cnt++;
            }
        }
        if(cnt == k){
            for(int i = 1;i <= x;i ++){
                printf("%c",tmp[i]);
            }printf("\n");
            yyn = 1;return;
        }
        return;
    }
    tmp[id] = '0';
    dfs(x,id+1);
    if(yyn)return;
    tmp[id] = '1';
    dfs(x,id+1);
}
void work1(){
    n = read(),k = read();
    scanf("%s",s+1);
    for(int i = n;i <= 15;i ++){
        dfs(i,1);
        if(yyn){
            yyn = 0;return;
        }
    }
    printf("IMPOSSIBLE\n");
}
void work2(){
    n = read(),k = read();
    ll orn = n;
    scanf("%s",s+1);
    ll ans = n*(n+1)/2-1;
    if(ans > k){printf("IMPOSSIBLE\n");return;}
    while(k){
        while(ans + min(n+1,orn-1) <= k){
            n++;
            ans += min(n,orn-1);
        }
        for(int i = 1;i <= n;i ++)printf("0");
        if(ans == k){printf("\n");return;}
        printf("1");
        k -= ans;
        n = 0;ans = 0;
    }
    
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ll c = read(),T = read();
    while(T--){
        if(c <= 3)work1();
        else if(c <= 6)work2();
    }
    return 0;
}