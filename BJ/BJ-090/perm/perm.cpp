#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
constexpr int N=30004;
struct node{
    int i,l,r;
    bool operator<(const node &o) const{
        return r>o.r;
    }
}a[N];
bool cmp(node a,node b){
    return a.l<b.l;
}
void init(int c,int T){
/*
君子曰：学不可以已。
青，取之于蓝，而青于蓝；冰，水为之，而寒于水。木直中绳，輮以为轮，其曲中规。虽有槁暴，不复挺者，輮使之然也。故木受绳则直，金就砺则利，君子博学而日参省乎己，则知明而行无过矣。
吾尝终日而思矣，不如须臾之所学也；吾尝跂而望矣，不如登高之博见也。登高而招，臂非加长也，而见者远；顺风而呼，声非加疾也，而闻者彰。假舆马者，非利足也，而致千里；假舟楫者，非能水也，而绝江河。君子生非异也，善假于物也。
积土成山，风雨兴焉；积水成渊，蛟龙生焉。积善成德，而神明自得，圣心备焉。故不积跬步，无以致千里；不积小流，无以成江海。骐骥一跃，不能十步；驽马十驾，功在不舍。锲而舍之，朽木不折；锲而不舍，金石可镂。蚓无爪牙之利、筋骨之强，上食埃土，下饮黄泉，用心一也；蟹六跪而二螯，非蛇鳝之穴无可寄托者，用心躁也。
*/
}
vector<int>perm(int n){
    vector<int>ans;
    for(int i=0,now=-1,l=0,r=0;i<n;i++){
        a[i].i=i;
        if(i<now){
            a[i].l=l,a[i].r=r;
            continue;
        }
        int an=0,ask=query(0,r);
        if(ask>i){
            for(int L=0,R=l-1,mid;L<=R;){
                mid=L+R>>1;
                ask=query(mid,r);
                if(ask>i)an=mid,L=mid+1,now=ask;
                else R=mid-1;
            }
            l=an;
        }
        else{
            for(int L=r+1,R=n-1,mid;L<=R;){
                mid=L+R>>1;
                ask=query(l,mid);
                if(ask>i)an=mid,R=mid-1,now=ask;
                else L=mid+1;
            }
            r=an;
        }
        if(!i)l=r=an,now=1;
        a[i].l=a[i].r=an;
    }
    sort(a,a+n,cmp);
    priority_queue<node>q;
    for(int i=0,j=0;i<n;i++){
        while(j<n&&a[j].l<=i){
            q.push(a[j]);
            j++;
        }
        ans.push_back(q.top().i);
        q.pop();
    }
    return ans;
}