#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

const int INF = 2000000007;

struct Point {
    int x, y;
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

struct Node {
    vector<int> y;
    vector<int> to_left;
    vector<int> to_right;
};

class FractionalCascadingTree {
private:
    int n;
    vector<Point> pts;
    vector<Node> tree;

    // 1. Handles the Merge Sort logic and Fractional Cascading links
    void merge_and_link(int node, int left_child, int right_child) {
        int i = 0, j = 0;
        int left_size = tree[left_child].y.size() - 1; // Exclude INF sentinel
        int right_size = tree[right_child].y.size() - 1;
        int total_size = left_size + right_size;

        tree[node].y.reserve(total_size + 1);
        tree[node].to_left.reserve(total_size + 1);
        tree[node].to_right.reserve(total_size + 1);

        while (i < left_size && j < right_size) {
            if (tree[left_child].y[i] <= tree[right_child].y[j]) {
                tree[node].y.push_back(tree[left_child].y[i]);
                tree[node].to_left.push_back(i);
                tree[node].to_right.push_back(j);
                i++;
            }
            else {
                tree[node].y.push_back(tree[right_child].y[j]);
                tree[node].to_left.push_back(i);
                tree[node].to_right.push_back(j);
                j++;
            }
        }

        // Append remaining elements
        while (i < left_size) {
            tree[node].y.push_back(tree[left_child].y[i]);
            tree[node].to_left.push_back(i);
            tree[node].to_right.push_back(j);
            i++;
        }
        while (j < right_size) {
            tree[node].y.push_back(tree[right_child].y[j]);
            tree[node].to_left.push_back(i);
            tree[node].to_right.push_back(j);
            j++;
        }

        // Final sentinel to handle out-of-bounds gracefully
        tree[node].y.push_back(INF);
        tree[node].to_left.push_back(i);
        tree[node].to_right.push_back(j);
    }

    // 2. Translates real X coordinates to array indices via binary search
    pair<int, int> get_x_index_range(int l1, int r1) {
        int ql = lower_bound(pts.begin(), pts.end(), Point{ l1, -INF }) - pts.begin();
        int qr = upper_bound(pts.begin(), pts.end(), Point{ r1, INF }) - pts.begin() - 1;
        return { ql, qr };
    }

    // 3. Performs the single initial O(log n) binary search for Y coordinates
    pair<int, int> get_initial_y_pointers(int l2, int r2) {
        int idx1 = lower_bound(tree[0].y.begin(), tree[0].y.end(), l2) - tree[0].y.begin();
        int idx2 = lower_bound(tree[0].y.begin(), tree[0].y.end(), r2 + 1) - tree[0].y.begin();
        return { idx1, idx2 };
    }

    void build(int node, int l, int r) {
        if (l == r) {
            tree[node].y = { pts[l].y, INF };
            tree[node].to_left = { 0, 0 };
            tree[node].to_right = { 0, 0 };
            return;
        }

        int mid = l + (r - l) / 2;
        int left_child = 2 * node + 1;
        int right_child = 2 * node + 2;

        build(left_child, l, mid);
        build(right_child, mid + 1, r);

        merge_and_link(node, left_child, right_child);
    }

    int query_tree(int node, int l, int r, int ql, int qr, int idx1, int idx2) {
        if (idx1 == idx2) return 0;
        if (ql <= l && r <= qr) return idx2 - idx1;

        int mid = l + (r - l) / 2;
        int left_child = 2 * node + 1;
        int right_child = 2 * node + 2;
        int points_found = 0;

        if (ql <= mid) {
            int nxt_idx1 = tree[node].to_left[idx1];
            int nxt_idx2 = tree[node].to_left[idx2];
            points_found += query_tree(left_child, l, mid, ql, qr, nxt_idx1, nxt_idx2);
        }
        if (qr > mid) {
            int nxt_idx1 = tree[node].to_right[idx1];
            int nxt_idx2 = tree[node].to_right[idx2];
            points_found += query_tree(right_child, mid + 1, r, ql, qr, nxt_idx1, nxt_idx2);
        }

        return points_found;
    }

public:
    FractionalCascadingTree(const vector<Point>& input_pts) {
        pts = input_pts;
        n = pts.size();
        if (n > 0) {
            sort(pts.begin(), pts.end());
            tree.resize(4 * n);
            build(0, 0, n - 1);
        }
    }

    int query(int l1, int r1, int l2, int r2) {
        if (n == 0) return 0;

        pair<int, int> x_range = get_x_index_range(l1, r1);
        if (x_range.first > x_range.second) return 0;

        pair<int, int> y_pointers = get_initial_y_pointers(l2, r2);

        return query_tree(0, 0, n - 1, x_range.first, x_range.second, y_pointers.first, y_pointers.second);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<Point> input_pts(n);
    for (int i = 0; i < n; i++) {
        cin >> input_pts[i].x >> input_pts[i].y;
    }

    FractionalCascadingTree fcTree(input_pts);

    for (int i = 0; i < q; i++) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;

        cout << fcTree.query(l1, r1, l2, r2) << "\n";
    }

    return 0;
}