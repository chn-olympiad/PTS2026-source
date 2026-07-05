#include "perm.h"

#include <map>
#include <deque>
#include <cstring>
#include <algorithm>

#include <iostream>

int C;

int pos[30004], qr[30004], cnt = 0;

struct ListNode {
    int val;
    ListNode *prev, *next;

    ListNode(int x): val(x), prev(nullptr), next(nullptr) {}
};

void InsertPrev(ListNode *sf, ListNode *lf) {
    lf->prev = sf;
    sf->next = lf;
}

void InsertNext(ListNode *sf, ListNode *rt) {
    rt->next = sf;
    sf->prev = rt;
}

void DeleteNode(ListNode *sf) {
    if (sf->next != nullptr) sf->next->prev = sf->prev;
    if (sf->prev != nullptr) sf->prev->next = sf->next;
    delete sf;
    sf = nullptr;
}

void init(int c, int t) {
    C = c;
}

std::vector<int> perm(int n) {
    std::vector<int> ans(n, -1);

    memset(pos, 0, sizeof pos);
    memset(qr , 0, sizeof qr );

    std::deque<int> q;
    std::vector<int> nums;

    for (int i = 0; i < n; i++) {
        if (query(i, i)) {
            pos[0] = i; qr[0] = cnt = 1;
            q.push_back(0);
            break;
        }
    }

    while (cnt < n) {
        for (int i = pos[q.front()] - 1; i >= 0; i--) {
            int cur = query(i, pos[q.back()]);
            if (cur > cnt) {
                q.push_front(cnt);
                pos[cnt] = i;
                qr[cnt] = cur; cnt = cur;
                break;
            }
        }
        for (int i = pos[q.back()] + 1; i < n; i++) {
            int cur = query(pos[q.front()], i);
            if (cur > cnt) {
                q.push_back(cnt);
                pos[cnt] = i;
                // std::cout << cur << ' ' << cnt << std::endl;
                qr[cnt] = cur; cnt = cur;
                break;
            }
        }
    }

    while (!q.empty()) {
        nums.push_back(q.front());
        q.pop_front();
    }

    std::map<int, int> mp;

    for (int i = 0; i < nums.size(); i++) {
        ans[pos[nums[i]]] = nums[i];
        mp[nums[i]] = i;
    }

    std::vector<int> cp(nums);
    std::sort(cp.begin(), cp.end());

    /*for (int num: cp) {
        std::cout << num << ' ' << pos[num] << std::endl;
    }*/

    ListNode *lf, *rt;
    lf = rt = nullptr;

    for (int i = 1; i < cp.size(); i++) {
        if (pos[cp[i]] < pos[0]) {
            for (int j = pos[nums[mp[cp[i]] + 1]] - 1; j > pos[cp[i]]; j--) {
                if (lf == nullptr && rt == nullptr) {
                    lf = rt = new ListNode(j);
                } else {
                    ListNode *nl = new ListNode(j);
                    InsertPrev(nl, lf);
                    lf = nl;
                }
            }
            for (int j = cp[i] + 1; j < qr[cp[i]]; j++) {
                if (lf == nullptr) {
                    // std::cout << "Error.\n";
                } else {
                    ans[lf->val] = j;
                    if (lf->next != nullptr) {
                        lf = lf->next;
                        DeleteNode(lf->prev);
                    } else {
                        lf = rt = nullptr;
                    }
                }
            }
        } else if (pos[cp[i]] > pos[0]) {
            for (int j = pos[nums[mp[cp[i]] - 1]] + 1; j < pos[cp[i]]; j++) {
                if (lf == nullptr && rt == nullptr) {
                    lf = rt = new ListNode(j);
                } else {
                    ListNode *nr = new ListNode(j);
                    InsertNext(nr, rt);
                    rt = nr;
                }
            }
            for (int j = cp[i] + 1; j < qr[cp[i]]; j++) {
                if (lf == nullptr) {
                    // std::cout << "Error.\n";
                } else {
                    ans[lf->val] = j;
                    if (lf->next != nullptr) {
                        lf = lf->next;
                        DeleteNode(lf->prev);
                    } else {
                        lf = rt = nullptr;
                    }
                }
            }
        }
    }

    for (int j = cp[cp.size()-1] + 1; j < qr[cp[cp.size()-1]]; j++) {
        if (lf == nullptr) {
            // std::cout << "Error.\n";
        } else {
            ans[lf->val] = j;
            if (lf->next != nullptr) {
                lf = lf->next;
                DeleteNode(lf->prev);
            } else {
                lf = rt = nullptr;
            }
        }
    }

    // for (int num: ans) std::cout << num << ' ';
    // std::cout << std::endl;

    return ans;
}