/*

10 fen zhong miao le t1, 
hua san xiao shi shi zhong mei zuo chu lai t2, 
zui hou 1 xiao shi 20 fen zhong sui bian da le dian bao li, 
zou zai kuai zi ji de lu shang, 
wo gan shou dao le tian kong de hui an, 
ye gan shou dao le wu neng wei li.

update on 9:30:

zen me xie le yi bai nian. ji fei le.

update on 13:06:

kai shi shui jiao.

wcczygq.

smsjdgznh. wjbhdsjcj, zd, qq, rnctsddby. 

ydzjyyfb. jyhz, ejypm. smlzhdsjlgwdsxbyswfwh, egwptpcdjyzsjdcsxzlxxxch. zywrrm, tgqxzwfyyzjdhx, gfmhqyzrxw. zybwjdss, msxdnz, nqdhcdml, cnmzwdmdkq. 

zyzzbjyjjwgjfhdzyl. fbycjdpy, tdycjdjd, zzxsxzzwcygjtdskcf, ysjdhnles. gqdrzwfcl, wzbgsyggk. dwrrkwzmyczyzlzlxxxsj, zygcjqzz, zsydfhllwgqdzz, gsjknddtm. mhdsgclgwdst, wbxmyz. 

gqyjng, wdzhyxq. zsscsybg, ehyyzbdgbzgzdxt. zgwdzylcdlxxtz. 

wgznltl? wwwzj. 

update on 13:17:

yan chang 15 fen zhong? he yi wei.

*/
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef int ll;
ll pre[100002], suf[100002], a[100002], fv[100002], fp[100002];
priority_queue<pair<ll, ll> > pq;
void init(ll c, ll t) {
    // gunmu
}
std::vector<int> perm(int n) {
    ll p = n - 1;
    for (ll i = 0; i < n; i ++ ) pre[i] = suf[i] = fv[i] = fp[i] = 0;
    for (suf[p] = query(0, p - 1); suf[p]; p --, suf[p] = (p - 1 < 0 ? 0 : query(0, p - 1)));
    for (ll i = 0; i < p; i ++ ) pre[i] = (i == n - 1 ? 0 : query(i + 1, n - 1));
    for (ll i = 0; i < p; i ++ ) if (!i || pre[i] != pre[i - 1]) fv[a[i] = pre[i]] = 1, fp[i] = 1;
    for (ll i = n - 1; i >= p; i -- ) if (i == n - 1 || suf[i] != suf[i + 1]) fv[a[i] = suf[i]] = 1, fp[i] = 1;
    while (! pq.empty()) pq.pop();
    for (ll i = 0; i < n; i ++ ) if (! fp[i]) pq.push({max(pre[i], suf[i]), i});
    for (ll v = n - 1; v < n && ! pq.empty(); ) {
        while (fv[v]) v --;
        a[pq.top().second] = v; fv[v] = 1; pq.pop();
    }
    vector<ll> ans;
    ans.clear();
    for (ll i = 0; i < n; i ++ ) ans.push_back(a[i]);
    return ans;
}