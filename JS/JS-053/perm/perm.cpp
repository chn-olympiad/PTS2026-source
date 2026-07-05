#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

vector<int>ans;

int C;
int qr[30005],q0[30005],qn[30005];//,Q[15][15];
void init(int c, int t){C=c;}
// int a[15],p[15],cnt[15];
std::vector<int> perm(int n){
    ans.clear();
    ans.resize(n,-1);
    memset(qr,-1,sizeof(qr));
    memset(q0,-1,sizeof(q0));
    memset(qn,-1,sizeof(qn));
    if(C==9||C==10){
        qr[0]=1,ans[0]=0;
        int mn=0;
        for(int i=1;i<n;i++)qr[i]=query(0,i);
        for(int i=1;i<n;i++){
            if(qr[i]==qr[i-1])continue;
            ans[i]=++mn;
            for(int j=0;j<i;j++){
                if(ans[j]!=-1)continue;
                ans[j]=++mn;
                if(mn==qr[i]-1)break;
            }
        }
        for(int i=0;i<n;i++){
            if(ans[i]==-1)ans[i]=++mn;
        }
        return ans;
    }
    if(C==11||C==12){
        if(query(0,0)){
            qr[0]=1,ans[0]=0;int mx=n-1;
            for(int i=1;i<n;i++){
                qr[i]=query(0,i);
                if(qr[i]==qr[i-1]){
                    ans[n-1]=i;
                    mx=i;break;
                }
                else ans[i]=i;
            }
            for(int i=0;i<n;i++){
                if(ans[i]==-1)ans[i]=++mx;
            }
            return ans;
        }
        qr[n-1]=1,ans[n-1]=0;int mx=n-1;
        for(int i=n-2;i>=0;i--){
            qr[i]=query(i,n-1);
            if(qr[i]==qr[i+1]){
                ans[0]=n-1-i;
                mx=n-1-i;break;
            }
            else ans[i]=n-1-i;
        }
        for(int i=0;i<n;i++){
            if(ans[i]==-1)ans[i]=++mx;
        }
        return ans;
    }
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)>>1;
        if(query(0,mid)!=0)r=mid;
        else l=mid+1;
    }
    int p0=l,L=p0,R=p0,E=-1,mn=0;
    ans[l]=0;
    qr[p0]=1;
    if(query(0,p0)==1)E=1;
    for(int D=1;D<n;D++){
        if(E==1){
            R++;
            qr[R]=query(L,R);
            if(qr[R]==mn+1){
                if(R==n-1)E=-1;
                continue;
            }
            ans[R]=++mn;
            for(int i=L;i<=R;i++){
                if(ans[i]==-1)ans[i]=++mn;
                if(mn==qr[R]-1)break;
            }
            if(R==n-1)E=-1;
            else{
                if(qn[L]==-1)qn[L]=query(L,n-1);
                if(qn[L]==mn+1)E=-1;
            }
        }
        else{
            L--;
            qr[L]=query(L,R);
            if(qr[L]==mn+1){
                if(L==0)E=1;
                continue;
            }
            ans[L]=++mn;
            for(int i=L;i<=R;i++){
                if(ans[i]==-1)ans[i]=++mn;
                if(mn==qr[L]-1)break;
            }
            if(L==0)E=1;
            else{
                if(q0[R]==-1)q0[R]=query(0,R);
                if(q0[R]==mn+1)E=1;
            }
        }
    }
    for(int i=0;i<n;i++)if(ans[i]==-1)ans[i]=++mn;
    return ans;
}


// signed main() {
//     // freopen("perm2.in","r",stdin);
//     // freopen("test.out","w",stdout);
//     int c, t, m = 0;
//     std::cin >> c >> t;
//     init(c, t);
//     // cout<<"***"<<endl;
//     for (int i = 1; i <= t; i++) {
//         int n;
//         std::cin >> n;
//         std::vector<int> p(n);
//         for (int j = 0; j < n; j++) std::cin >> p[j];
//     // cout<<"***"<<endl;
//         grader::n = n;
//         grader::m = 0;
//         grader::p = p;
//         auto q = perm(n);

//         // cout<<"ans : ";
//         // for(int j=0;j<n;j++) cout<<q[j]<<" ";
//         // cout<<'\n';

//         if (static_cast<int>(q.size()) != n) {
//             std::cout << "Invalid operation." << std::endl;
//             return 0;
//         }
//         std::vector<int> f(n);
//         for (int j = 0; j < n; j++) {
//             if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                 std::cout << "Wrong answer. *" << std::endl;
//                 return 0;
//             }
//             f[q[j]] = 1;
//         }
//         for (int l = 0; l < n; l++)
//             for (int r = l + 1; r < n; r++) {
//                 int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                 int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                 if (resp != resq) {
//                     std::cout << "Wrong answer." << std::endl;
//                     return 0;
//                 }
//             }
//         m = std::max(m, grader::m);
//     }
//     std::cout << "Correct.\n" << m << std::endl;
//     return 0;
// }
