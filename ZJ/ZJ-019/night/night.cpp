#include <bits/stdc++.h>
#define ll long long 
#define v1 first 
#define v2 second 
#define sc scanf 
#define pr printf 
#define INf 0x3f3f3f3f3f3f3f3fll
#define IINf 0x3f3f3f3f
#define lowbit(x) ((x)&(-(x)))
using namespace std;
const int N=260;
int a[N];
int b[N];
int p[4];
vector<int> op;
vector<int> mp[N][N];
void add(vector<int> &x,const vector<int> &y){
    for(auto z:y)x.push_back(z);
}
void get_sr(pair<int,int> k){
    if(mp[k.v1][k.v2].size())return void();
    if(max(k.v1,k.v2)<=1){
        return void();
    }
    if(k.v1>k.v2){
        vector<int> ans;
        for(int i=1; i <= k.v1/2; i++)ans.push_back(1);
        pair<int,int> res={k.v1%2,k.v2+k.v1/2};
        get_sr(res);
        add(ans,mp[res.v1][res.v2]);
        mp[k.v1][k.v2]=ans;
    }
    else{
        vector<int> ans;
        for(int i=1; i <= k.v2/2; i++)ans.push_back(2);
        pair<int,int> res={k.v1+k.v2/2,k.v2%2};
        get_sr(res);
        add(ans,mp[res.v1][res.v2]);
        mp[k.v1][k.v2]=ans;
    }
}
void func(vector<int> &vv1,vector<int> &vv2,int tp){
    if(vv1.size()){
        int sum=0;
        for(auto y:vv1)sum^=y;
        if(!tp)add(op,mp[vv1.size()][0]);
        else add(op,mp[0][vv1.size()]);
        if(vv1.size()%3==1)
            vv1={sum};
        else if(vv1.size()%3==2){
            vv1.clear();vv2.push_back(sum);
        }
        else {
            vv1={vv1.front()};vv2.push_back(sum^vv1.front());
        }   
    }
}
int main(){
    for(int i=1; i < N; i++){
        get_sr({i,0});
        get_sr({0,i});
    }
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int _,t;
    sc("%d%d",&_,&t);
    while(t--){
        int n,m;
        sc("%d%d",&n,&m);
        for(int i=1; i <= n; i++)sc("%d",&a[i]);
        for(int j=1; j <= m; j++)sc("%d",&b[j]);
        if(m==1){
            int sum=0;
            for(int i=1; i <= n; i++)sum^=a[i];
            if(sum==b[1]){
                pr("Yes\n");
                for(int i=1; i < n; i++)pr("1 ");pr("\n");
            }
            else {
                pr("No\n");
            }
            continue;
        }
        if(m==2){
        bool ok=0;
        for(int i=0; i <= n; i++){
            for(int j=0; j+i < n; j++){
                if(!i&&!j)continue;
                vector<int> vv1,vv2,vv3;
                op.clear();
                for(int l=1; l <= i; l++)vv1.push_back(a[l]);
                reverse(vv1.begin(),vv1.end());
                for(int l=i+1; l+j<= n; l++)vv2.push_back(a[l]);
                for(int l=n-j+1; l <= n; l++)vv3.push_back(a[l]);
                while(vv1.size()>1||vv3.size()>1){
                    func(vv1,vv3,0);func(vv3,vv1,1);
                }
                if(!(vv1.size()&&vv3.size())){
                    if(vv1.size()){
                        while(vv1.size()>1||vv2.size()>1){
                            func(vv2,vv1,1);func(vv1,vv2,0);
                        }   
                        if(vv1.size()&&vv2.size()){
                            if(vv1.front()==b[1]&&vv2.front()==b[2]){
                                ok=1;break;
                            }
                        }
                    }
                    else {
                        reverse(vv2.begin(),vv2.end());
                        while(vv2.size()>1||vv3.size()>1){
                            func(vv2,vv3,0);func(vv3,vv2,1);
                        }
                        if(vv2.size()&&vv3.size()){
                            if(vv2.front()==b[1]&&vv3.front()==b[2]){
                                ok=1;break;
                            }
                        }
                    }
                }
                op.clear();
                vv1.clear();vv2.clear();vv3.clear();
                for(int l=1; l <= i; l++)vv1.push_back(a[l]);
                reverse(vv1.begin(),vv1.end());
                for(int l=i+1; l+j<= n; l++)vv2.push_back(a[l]);
                for(int l=n-j+1; l <= n; l++)vv3.push_back(a[l]);
                while(vv1.size()>1||vv3.size()>1){
                    func(vv3,vv1,1);func(vv1,vv3,0);
                }
                if(!(vv1.size()&&vv3.size())){
                    if(vv1.size()){
                        while(vv1.size()>1||vv2.size()>1){
                            func(vv2,vv1,1);func(vv1,vv2,0);
                        }   
                        if(vv1.size()&&vv2.size()){
                            if(vv1.front()==b[1]&&vv2.front()==b[2]){
                                ok=1;break;
                            }
                        }
                    }
                    else {
                        reverse(vv2.begin(),vv2.end());
                        while(vv2.size()>1||vv3.size()>1){
                            func(vv2,vv3,0);func(vv3,vv2,1);
                        }
                        if(vv2.size()&&vv3.size()){
                            if(vv2.front()==b[1]&&vv3.front()==b[2]){
                                ok=1;break;
                            }
                        }
                    }
                }
            }
            if(ok)break;
        }
        if(ok){
            pr("Yes\n");
            for(auto y:op)pr("%d ",y);
            pr("\n");
        }
        else pr("No\n");
        continue;
        }
        bool ok=1;
        for(int i=0; i < 1<<n-m; i++){
            vector<int> now;
            for(int l=1; l <= n; l++)now.push_back(a[l]);
            for(int j=0; j < n-m; j++){
                if(i>>j&1){
                    int res=now.back();now.pop_back();
                    int res2=now.back();now.pop_back();
                    reverse(now.begin(),now.end());now.push_back(res^res2);
                    reverse(now.begin(),now.end());
                }
                else {
                    reverse(now.begin(),now.end());
                    int res=now.back();now.pop_back();
                    int res2=now.back();now.pop_back();
                    reverse(now.begin(),now.end());now.push_back(res^res2);
                }
            }
            ok=1;
            for(int i=0; i < now.size(); i++)ok&=now[i]==b[i+1];
            if(ok){
                pr("Yes\n");
                for(int j=0; j < n-m; j++){
                    pr("%d ",(i>>j&1)+1);
                }
                pr("\n");break;
            }
        }
        if(!ok){
            pr("No\n");
        }
    }
    return 0;
}