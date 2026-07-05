#include<bits/stdc++.h>
#include "perm.h"
#define maxn 30100

using namespace std;


void init(int c,int t){
    return ;
}

std::vector<int> perm(int n){
    int a[maxn];
    std::vector<int> q;
    int find0;
    for(int i=0;i<n;i++){
        int c=query(i,i);
        if(c==1){find0=i;break;}
    }
    int l=find0,r=find0;
    a[find0]=0;
    int tot=1;
    while(l>=0 && r<=n-1){
        if(l==0){
            for(int i=r+1;i<n;i++) a[i]=tot++;
            break;
        }
        else if(r==n-1){
            for(int i=l-1;i>=0;i--) a[i]=tot++;
            break;
        }
        else{
            int num1=query(l-1,r);
            int num2=query(l,r+1);
            if(num1>num2) a[--l]=tot++;
            else a[++r]=tot++;
        }
    }
    for(int i=0;i<n;i++) q.push_back(a[i]);
    return q;
}
/*
zhen de shi fu le wo bu hui jiao hu.
liang dao jiao hu gen ben bu shi ren.
fa zuo le san ge xiao shi,shi ren lei a.
bao li dou bu tai hui xie,ye bu zhi dao yao bu yao jia tou wen jian.

pai lie you xi (perm)
zhe shi yi dao jiao hu ti.
[ti mu miao shu]
xiao H he xiao L zheng zai wan yi ge cai pai lie de you xi.
xiao H you yi ge 0 ~ n - 1 de pai lie p = [p0,p1,...,pn-1].xian zai xiao L zhi dao le pai lie de chang du n,ta xi wang tong guo zhi ding de xun wen fang shi cai chu zhe ge pai lie p.ju ti de,xiao L ke yi xiang xiao H ti chu ru xia xing shi de xun wen:
gei ding fei fu zheng shu l,r man zu 0 <= l <= r <= n - 1,qiu pl,...,pr zhong wei chu xian guo de zui xiao fei fu zheng shu.
bu guo xiao H he xiao L fa xian,ji bian ke yi jing xing ren yi duo ci de xun wen,you shi ye bu zu yi wei yi que ding zhe ge pai lie p.yu shi liang ren yue ding:jia she xiao H de da an shi p,er xiao L cai ce de pai lie shi q,ru guo zai p he q zhe liang ge pai lie zhong,dui yu ren yi 0 <= l <= r <= n - 1,qu jian pl,...,pr zhong wei chu xian guo de zui xiao fei fu zheng shu,shi zhong deng yu qu jian ql,...,qr zhong wei chu xian guo de zui xiao fei fu zheng shu,na me jiu ren wei xiao L de cai ce shi zheng que de.
wei le zeng jia you xi de nan du,xiao H xian zhi le xiao L de xun wen ci shu.ni xu yao bang xiao L cai chu xiao H de pai lie.
*/