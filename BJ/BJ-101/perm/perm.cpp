#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t){
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    //不是这个c和t从哪输入的啊 题上也没给我init的作用 不会写啊啊啊
    //出来的c和t都是随机的 随机到大t能把电脑卡死 好像有风扇在呼呼响
}

int get(vector <int> BF,int l,int r){
    int ret; ret=0;
    map <int,int> mp;

    for(int i=l;i<=r;i++){
        mp[BF[i]]=1;
        while(mp[ret]){
            ret++;
        }
    }

    return ret;
}

vector <int> perm(int n){
    vector <int> BF;
    for(int i=0;i<n;i++){
        BF.push_back(i);
    }

    int mx; mx=1;
    for(int i=1;i<=n;i++){
        mx*=i;
    }

    int f; f=1;
    for(int op=1;op<=mx;op++){
        f=1;
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                if(query(i,j)!=get(BF,i,j)){
                    f=0;
                    break;
                }
                //cout<<i<<" "<<j<<" "<<query(i,j)<<" "<<get(BF,i,j)<<endl;
            }
        }
        if(f==1){
            break;
        }
        next_permutation(BF.begin(),BF.end());
    }
    return BF;
}
/*
紫last samurai拆弹好玩 熬过去就去勤
呜呜呜我arc底力全被wm吸走了...
*/
