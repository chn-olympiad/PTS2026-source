#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;
const ll N = 3e4+5;
ll C;
void init(int c,int t){
    C = c;
}
ll p[N],pos[N];
std::vector<int> perm(int n){
    memset(p,-1,sizeof(p));
    memset(pos,0,sizeof(pos));
    if(C <= 8||C > 12){
        ll l = 0,r = n-1,ans = 0;
        while(l < r){
            ll mid = l+r >> 1;
            if(query(0,mid) > 0){
                r = mid;
            }else l = mid+1;
        }
        p[l] = 0;
        ll lid = l,rid = l;
        ll val = 1;
        while(l >= 0&&r < n){
            ll tmppos = -1,nval = val+1;
            if(l == 0&&r == n-1)break;
            if(l != 0){
                //cout<<l<<" "<<r<<endl;
                if(query(0,r) > val){
                    //cout<<l<<" "<<r<<" YES\n";
                    ll L = 0,R = l-1;
                    while(L < R){
                        ll mid = L+R+1 >> 1;
                        ll QQ = query(mid,r);
                        if(QQ > val)L = mid;
                        else R = mid-1;
                    }
                    tmppos = L,nval = query(L,r);
                    //cout<<val<<" "<<nval<<endl;
                }
            }
            if(-1==tmppos){
                ll L = r+1,R = n-1;
                while(L < R){
                    ll mid = L+R >> 1;
                    ll QQ = query(l,mid);
                    if(QQ > val)R = mid;
                    else L = mid+1;
                }
                tmppos = L,nval = query(l,R);
            }
            p[tmppos] = val;
            l = min(l,tmppos),r = max(r,tmppos);
            for(int i = val+1;i < nval;i ++){
                while(lid >= 0&&p[lid] != -1)lid--;
                while(rid < n&&p[rid] != -1)rid ++;
                if(lid < l){
                    p[rid] = i;
                }else p[lid] = i;
            }
            val = nval;
        }
    }else if(C >= 9&&C <= 10){
        ll lv = 1,id = 1;
        p[0] = 0;
        for(int i = 1;i < n;i ++){
            ll tmp = query(0,i);
            if(tmp > lv){
                p[i] = lv;
                for(int j = lv+1;j < tmp;j ++){
                    while(p[id] != -1)id ++;
                    p[id] = j;
                }
                lv = tmp;
            }
        }
    }else{
        ll l = 0,r = n-1,ans = 0;
        while(l < r){
            ll mid = l+r >> 1;
            if(query(0,mid) > 0){
                r = mid;
            }else l = mid+1;
        }
        p[l] = 0;
        ll curr = 1;
        while(l >= 0&&r < n){
            if(l == 0){
                while(r < n){
                    p[++r] = curr++;
                }
                break;
            }else if(r == n-1){
                while(l){
                    p[--l] = curr++;
                }
                break;
            }else{
                ll tmp2 = query(l-1,r),tmp1 = query(l,r+1);
                if(tmp1 > tmp2){
                    p[++r] = curr++;
                }else p[--l] = curr++;
            }
        }
    }
    vector<int> perm;
    for(int i = 0;i < n;i ++)perm.push_back(p[i]);
    return perm;
}