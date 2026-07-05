#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

void init(int c,int t){
    return ;
}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    report(n*(n-1)/2);
}
/*
[ti mu bei jing]
xing tu pu jiu de,wei bi shi gui tu.
dan you ren xun zhe ta,bian bu suan mi lu.
[ti mu miao shu]
ye kong zhong gong you n ke xing chen,bian hao wei 1 ~ n.chu shi shi,ye kong zhong gong you m tiao guang gui,qi zhong di i(0 <= i < m) tiao guang gui lian jie xing chen ui he vi.
gu ji zhong ji zai le yi zhong shen mi de yi shi,ke yi gai bian ye kong zhong de guang gui de zhuang tai.ju ti de,mei ci ju xing yi shi shi,xu yao xuan ze qia hao k ke hu bu xiang tong de xing chen,ran hou gai bian zhe xie xing chen zhi jian de guang gui de zhuang tai.ju ti de,she xuan ze de xing chen de bian hao fen bie wei s0,...,sk-1,ze dui yu suo you 0 <= i < j <= k - 1,ruo xing chen si yu xing chen sj zhi jian ci shi cun zai guang gui,ze gai guang gui hui bei shan chu;ruo bu cun zai,ze hui xin zeng yi tiao lian jie ta men de guang gui.you yu yi shi de hao cai you xian,zhe zhong yi shi zhi neng jin xing zhi duo p(p >= n(n - 1) / 2) ci.
dang cun zai geng duo de guang gui shi, ye kong ye hui bian de geng jia cui can.ni xu yao qiu chu zai ju xing zhi duo p ci yi shi hou,ye kong zhong guang gui shu liang de zui da zhi,bing jin ke neng de gei chu yi zhong xiang xing de ju xing yi shi de fang an.
*/