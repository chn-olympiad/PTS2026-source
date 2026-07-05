#include "perm.h"
#include <cstdio>
const int N = 3e4 + 10, S = (1 << 20) + 10;
int loc[N], x[N], nq;
struct Have{
    int l, r, x, y;
}have[N];
struct No{
    int l, r, x;
}no[N];
int que[109][109], pop_count[S], s[N];
std::vector<int> ans, a;
bool used[N];
void init(int c, int t) {
    for(int i = 0; i < (1 << 10) + 10; i++) pop_count[i] = pop_count[i >> 1] + (i & 1);
    return;
}
int at(int s, int i){
    return (s >> i) & 1;
}
int cl(int s, int l, int r){
    int s1 = ((1 << (r - l + 1)) - 1) << l;
    return pop_count[s & s1];
}
bool f;
void dfs(int t, int n){
    if(f) return;
    if(t > n - 1){
        f = true;
        for(int i = 0; i < n; i++) ans[i] = a[i];
        return;
    }
    for(int i = 0; i < n; i++){
        bool ck = 1;
        for(int j = 0; j <= t; j++){
            int s1 = s[j];
            s1 |= (1 << i);
            int x = que[j][t];
            if((x == 0 && at(s1, x)) || !(cl(s1, 0, x - 1) == x && !at(s1, x))){
                ck = false;
                break;
            }
        }
        if(!used[i] && ck){
            a[t] = i;
            used[i] = 1;
            for(int j = 0; j <= t; j++){
                s[j] |= (1 << i);
            }
            dfs(t + 1, n);
            for(int j = 0; j <= t; j++){
                s[j] ^= (1 << i);
            }
            used[i] = 0;
            a[t] = -1;
        }
    }
}
std::vector<int> perm(int n) {
    if(n <= 10){
        ans.clear(), a.clear();
        ans.resize(n);
        a.resize(n);
        nq = 0;
        for(int i = 0; i < n; i++){
            for(int j = i; j < n; j++){
                que[i][j] = query(i, j);
            }
        }
        f = false;
        dfs(0, n);
        return ans;
    }else{
        std::vector<int> res, rest_num, rest_loc;
        res.resize(n);
        for(int i = 0; i < n; i++) loc[i] = x[i] = res[i] = -1;
        for(int i = 0; i < n; i++){
            if(query(i, i) != 0){
                loc[0] = i;
                res[i] = 0;
                break;
            }
        }
        //n times
        for(int j = loc[0] + 1; j < n; j++){
            if(query(loc[0], j) != 1){
                loc[1] = j;
                res[j] = 1;
                break;
            }
        }
        if(loc[1] == -1){
            for(int j = 0; j < loc[0]; j++){
                if(query(j, loc[0]) != 1){
                    loc[1] = j;
                    res[j] = 1;
                    break;
                }
            }
        }
        //3n times
        int ch = 0, cn = 0;
        // printf("loc1 = %d loc0 = %d\n", loc[1], loc[0]);
        if(loc[1] < loc[0]){
            x[0] = 0;
            x[1] = 1;
            int tail = 1, las = query(loc[1], loc[0]);
            for(int j = loc[1] - 1; j >= 0; j--){
                int cur = query(j, loc[0]);
                if(cur != las){
                    //found las
                    have[++ch] = {loc[x[tail]] + 1, loc[x[tail - 1]] - 1, x[tail] + 1, las - 1};
                    x[++tail] = las;
                    loc[las] = j;
                    res[j] = las;
                    las = cur;
                }
            }
            have[++ch] = {loc[x[tail]] + 1, loc[x[tail - 1]] - 1, x[tail] + 1, las - 1};
            if(loc[x[tail]] != 0){
                no[++cn] = {0, loc[x[tail]] - 1, las};
            }
        }else{
            x[0] = 0;
            x[1] = 1;
            int tail = 1, las = query(loc[0], loc[1]);
            for(int j = loc[1] + 1; j < n; j++){
                int cur = query(loc[0], j);
                if(cur != las){
                    //found las
                    have[++ch] = {loc[x[tail - 1]] + 1, loc[x[tail]] - 1, x[tail] + 1, las - 1};
                    x[++tail] = las;
                    loc[las] = j;
                    res[j] = las;
                    las = cur;
                }
            }
            have[++ch] = {loc[x[tail - 1]] + 1, loc[x[tail]] - 1, x[tail] + 1, las - 1};
            if(loc[x[tail]] != n - 1){
                no[++cn] = {loc[x[tail]] + 1, n - 1, las};
            }
        }

        // for(int i : res) printf("%d ", i);
        // putchar(10);
        for(int i = 1; i <= ch; i++){
            int l = have[i].l, r = have[i].r, x = have[i].x, y = have[i].y;
            if(l > r || x > y) continue;
            // printf("l = %d r = %d x = %d y = %d\n", l, r, x, y);
            int en = l + y - x, num = x;
            for(int j = l; j <= en; j++){
                loc[num++] = j;
                res[j] = num - 1;
            }
        }
        // for(int i : res) printf("%d ", i);
        // putchar(10);
        if(cn){
            for(int i = 0; i < n; i++) if(res[i] != -1 && !(no[cn].l <= i && i <= no[cn].r)){
                res[i] = no[cn].x;
                loc[res[i]] = i;
                break;
            }
        }
        rest_num.clear();
        for(int i = 0; i < n; i++){
            if(loc[i] == -1) rest_num.push_back(i);
        }
        rest_loc.clear();
        for(int i = 0; i < n; i++){
            if(res[i] == -1) rest_loc.push_back(i);
        }
        // if(rest_num.size() != rest_loc.size()){
            // printf("!!!!!!!!\n");
        // }
        for(int i = 0; i < (int)rest_num.size(); i++){
            int num = rest_num[i], lc = rest_loc[i];
            // printf("num = %d lc = %d\n", num, lc);
            loc[num] = lc;
            res[lc] = num;
        }
        return res;
    }
    
}