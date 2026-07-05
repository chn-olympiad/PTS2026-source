#include "perm.h"
using namespace std;
const int N=3e4+5;
void init(int c,int t){
    return;
}
int vis[N];
int flagl[N],flagr[N];
/*namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    //cout<<"##"<<" "<<l<<" "<<r<<endl;
    return grader::query(l, r);
}*/
set<int>S;
vector<int>perm(int n){
    int now=0,nowl=0,nowr=0;
    vector<int>anss;
    for(int i=1;i<=n;i++){
        anss.push_back(-1);
    }
    while(now<=n){
        //cout<<"F"<<" "<<now<<endl;
        //cout<<nowl<<" "<<nowr<<endl;
        if(!nowl){
            //cout<<"#"<<endl;
            int l=1,r=n,ans=0;
            while(l<=r){
                //cout<<l<<" "<<r<<endl;
                int mid=(l+r)/2;
                int x=query(0,mid-1);
                if(x==0){
                    l=mid+1;
                }
                else{
                    r=mid-1;
                    ans=mid;
                }
            }
            nowl=nowr=ans;
            anss[nowl-1]=0;
            now++;
            //cout<<0<<endl;
        }
        else{
            int x=query(nowl-1,nowr-1);
            if(x>now){
                for(;now<x;now++){
                    flagl[now]=nowl;
                    flagr[now]=nowr;
                }
                now=x;
                continue;
            }
            int x1=query(0,nowr-1);
            if(x1>now){
                //cout<<"#"<<" "<<now<<endl;
                int l=1,r=nowl-1,ans=0;
                while(l<=r){
                    int mid=(l+r)/2;
                    int xx=query(mid-1,nowr-1);
                    if(xx<=now){
                        r=mid-1;
                    }
                    else{
                        ans=mid;
                        l=mid+1;
                    }
                }
                anss[ans-1]=now;
                //cout<<now<<endl;
                now++;
                nowl=min(nowl,ans);
                nowr=max(nowr,ans);
            }
            else{
                int l=nowr+1,r=n,ans=0;
                while(l<=r){
                    int mid=(l+r)/2;
                    int xx=query(nowl-1,mid-1);
                    if(xx<=now){
                        l=mid+1;
                    }
                    else{
                        r=mid-1;
                        ans=mid;
                    }
                }
                anss[ans-1]=now;
                //cout<<now<<endl;
                now++;
                nowl=min(nowl,ans);
                nowr=max(nowr,ans);
            }
        }
    }
    for(int i=0;i<n;i++){
        if(anss[i]!=-1) vis[anss[i]]=1;
        else    S.insert(i);//cout<<anss[i]<<" ";
    }
    S.clear();
    /*for(int i=7;i<=10;i++){
        cout<<flagl[i]<<" "<<flagr[i]<<endl;
    }*/
    for(int i=0;i<n;i++){
        if(!vis[i]){
            auto id=lower_bound(S.begin(),S.end(),flagl[i]);
            int xx=(*id);
            anss[xx]=i;
            S.erase(xx);
        }
    }
    //cout<<"\n";
    now=0;
    for(int i=0;i<n;i++){
        //cout<<now<<"\n";
        if(anss[i]==-1){
            anss[i]=now;
            vis[now]=1;
        }
    }
    for(int i=0;i<=n;i++){
        vis[i]=0;
    }
    return anss;
}
/*signed main() {
    freopen("perm.in","r",stdin);
    //freopen("perm.out","w",stdout);
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                        cout<<l<<" "<<r<<endl;
                        cout<<"#"<<" "<<resp<<" "<<resq<<endl;
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
        cout<<m<<endl;
    }
    return 0;
    cout<<"111"<<endl;
    cout << "Correct" << endl<<m <<endl;
    return 0;
}*/
