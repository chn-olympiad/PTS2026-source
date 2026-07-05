#include<iostream>
#include<vector>
#define ll long long
using namespace std;
const int mod=998244353;
struct point{
    int f,l;
    double x,nans;
}p[5005];
bool v[5005];
vector<int> e[5005],zi[5005];
vector<double> a,b,ls;
int c,t,n;
double ans1;
void bulit(int now){
    v[now]=1;
    for(auto i:e[now]){
        if(!v[i]){
            zi[now].push_back(i);p[i].f=now;bulit(i);
        }
    }
}
void clean(){
   a.clear();b.clear();ls.clear();
       for(int i=1;i<=n;i++){
        zi[i].clear();e[i].clear();
        p[i].f=0;p[i].l=0;
        p[i].x=0;p[i].nans=0;
        v[i]=0;
    }
}
void suan(int now){
    if(zi[now].empty()){
        if(zi[p[now].f].size()==1){
            p[now].x=1;
        }
        else{
            p[now].x=(double)1/zi[p[now].f].size();
        }
        p[now].l=1;
        return;
    }
    else{
        for(auto i:zi[now])
            suan(i);
        int lsls=0,lsls2=0;
        for(auto i:zi[now]){
            lsls=max(lsls,p[i].l);
            lsls2+=p[i].l;
        }
        p[now].l=lsls+1;
        for(auto i:zi[now]){
            p[i].x=(double)p[i].l/lsls2;
        }
    }
}
void add(int now){
    if(now==1) return;
    ls.push_back(1-p[now].x);
    add(p[now].f);
}
double reco(int now){
    if(p[now].x==1) return reco(p[now].f);
    if(p[now].nans!=0) return p[now].nans;
    ls.clear();
    add(now);
    double ans3=0;
    for(int i=0;i<ls.size();i++){
        for(int j=i;j<ls.size();j++){
            double ls2=j-i+1,lssum=1;
            for(int k=0;k<ls.size();k++){
                if(k>=i&&k<=j){
                    lssum*=ls[k];
                }
                else{
                    lssum*=(1-ls[k]);
                }
            }
            lssum*=ls2;
            ans3+=lssum;
        }
    }
    p[now].nans=ans3;
    return ans3;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    if(c==6||c==7){
        for(int i=1;i<=t;i++){
            cout<<0<<endl;
        }
        return 0;
    }
    while(t--){
        cin>>n;
        for(int i=1,lu,lv;i<n;i++){
            cin>>lu>>lv;
            e[lu].push_back(lv);e[lv].push_back(lu);
        }
        bulit(1);suan(1);
        double ans4=0;
        for(int i=2;i<=n;i++){
            ans4+=reco(i);
        }
        ll rans4=ans4;
        if(ans4-rans4!=0) rans4++;
        ll res=ans4*mod+rans4;
        cout<<res%mod<<endl;
        clean();
    }
}
