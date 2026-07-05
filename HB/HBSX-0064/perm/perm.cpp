#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int num[30010],pl[30010],nowl,nowr,n,p[30010],last[30010];
bitset<30010> flag,pos;
void update(int x) {
    nowl=min(nowl,pl[x]);
    nowr=max(nowr,pl[x]);
}
// int query(int l,int r) {
//     bitset<3010> tmp;
//     tmp.set();
//     for(int i=l;i<=r;i++) tmp[p[i]]=0;
//     return tmp._Find_first(); 
// }
void initial(int len) {
    flag.set(); pos.set();
    nowl=INT_MAX,nowr=INT_MIN;
    memset(pl,-1,(len+1)*sizeof(int));
    memset(num,-1,(len+1)*sizeof(int));
}
// bool check(int a[],int b[]) {
//     bitset<1100> nowa,nowb;
//     for(int i=0;i<n;i++) {
//         for(int j=i;j<n;j++) {
//             nowa.set(); nowb.set();
//             for(int k=i;k<=j;k++) {
//                 nowa[a[k]]=0;
//                 nowb[b[k]]=0;
//             }
//             if(nowa._Find_first()!=nowb._Find_first()) {
//                 cout<<"error: "<<i<<" "<<j<<'\n';
//                 cout<<"simu: "<<nowa._Find_first()<<" "<<nowb._Find_first()<<'\n';
//                 return 0;
//             }
//         }
//     }
//     return 1;
// }
void init(int c, int t) {return;}
std::vector<int> perm(int n) {
    initial(n);
    num[0]=query(1,n-1); pl[num[0]]=0; flag[num[0]]=0; pos[0]=0;
    num[n-1]=query(0,n-2); pl[num[n-1]]=n-1; flag[num[n-1]]=0; pos[n-1]=0;
    for(int i=0;i<n;i++) {
        // cerr<<nowl<<" "<<nowr<<'\n';
        // cerr<<i<<" ";
        int l,r;
        if(nowl<=1&&nowr>=n-2) break;
        //now we need to confirm the place of number i
        if(!flag[i]) {update(i); continue;} // has already been confirmed
        if(nowl!=INT_MAX&&nowl!=nowr&&query(nowl,nowr)>i) {
            int place=pos._Find_next(nowl);
            num[place]=i;
            pl[i]=place;
            flag[i]=0;
            pos[place]=0;
            continue;
        }
        if(nowl>1&&query(1,nowr)>i) {l=1,r=nowl-1;}
        else if(nowl!=INT_MAX) {l=nowr+1,r=n-2;}
        else {l=1,r=n-2;}
        while(l<r) {
            // cerr<<l<<" "<<r<<'\n';
            int mid=(l+r)>>1;
            if(nowl==INT_MAX) { // zero has not been confirmed yet
                if(query(l,mid)>0) r=mid;
                else l=mid+1;                
            }
            else if(r<nowl) { //current area is on the leftside of the confirmed area
                if(query(mid,nowr)>i) {
                    if(l==mid) {
                        if(query(r,nowr)>i) l=r;
                        else r=l;
                        break;
                    }
                    l=mid;
                }
                else r=mid-1;
            }
            else if(l>nowr) { //current area is on the rightside of the confirmed area
                if(query(nowl,mid)>i) {
                    if(r==mid) {
                        if(query(l,nowl)>i) r=l;
                        else l=r;
                        break;
                    }
                    r=mid;
                }
                else l=mid+1;
            }
        }
        num[l]=i; pl[i]=l; pos[l]=0; flag[i]=0;
        update(i);
    }
    vector<int> ans;
    ans.clear();
    for(int i=0;i<=n-1;i++) {
        if(num[i]==-1) {
            int tnum=flag._Find_first();
            flag[tnum]=0;
            num[i]=tnum;
        }
    }
    for(int i=0;i<n;i++) ans.push_back(num[i]);
    return ans;
}
// void debug() {
//     for(int i=0;i<n;i++) cout<<p[i]<<" ";
//     cout<<'\n';
//     for(int i=0;i<n;i++) cout<<last[i]<<" ";
//     cout<<'\n';
// }
// int main() {
//     freopen("perm.in","r",stdin);
//     int c, t, m = 0;
//     std::cin >> c >> t;
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         std::cin >> n;
//         for (int j = 0; j < n; j++) std::cin >> p[j];
//         // cerr<<i<<" ";
//         auto q = perm(n);
//         for(int j=0;j<n;j++) last[j]=q[j];
//         // debug();
//         if(!check(p,last)) cout<<"Wrong!!!"<<'\n';
//     }
//     std::cout << "Correct.\n" << m << std::endl;
//     return 0;
// }
// 8:00 start 12:20 end