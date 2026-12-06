#define SHIFT 100000

static unsigned char counts[50000];

static inline int get_c(int i) {
    return (counts[i >> 2] >> ((i & 3) << 1)) & 3;
}

static inline void set_c(int i, int v) {
    int shift = (i & 3) << 1;
    counts[i >> 2] = (counts[i >> 2] & ~(3 << shift)) | (v << shift);
}

static int temp[20000][3];
static int* res[20000];
static int size[20000];

static void down(int* n, int p, int s) {
    int v = n[p];
    while ((p << 1) + 1 < s) {
        int c = (p << 1) + 1;
        if (c + 1 < s && n[c] < n[c+1]) c++;
        if (v >= n[c]) break;
        n[p] = n[c]; p = c;
    }
    n[p] = v;
}

static void hsort(int* n, int s) {
    for (int i = (s >> 1) - 1; i >= 0; i--) down(n, i, s);
    for (int i = s - 1; i > 0; i--) {
        int t = n[0]; n[0] = n[i]; n[i] = t;
        down(n, 0, i);
    }
}

int** threeSum(int* nums, int n_, int* returnSize, int** returnColumnSizes) {
    if (n_ < 3) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    int r = 0;

    hsort(nums, n_);

    int n = 0;
    for (int i = 0; i < n_; i++) {
        const int v = nums[i] + SHIFT;
        const int c = get_c(v);
        if (!c) nums[n++] = nums[i];
        if (c < 3) set_c(v, c+1);
    }

    for (int i = 0; i < n; i++) {
        const int a = nums[i];
        if (a > 0) break;
        const int ca = get_c(a + SHIFT);

        if (a==0) {
            if (ca == 3) {
                temp[r][0] = 0;
                temp[r][1] = 0;
                temp[r][2] = 0;
                res[r] = temp[r];
                size[r++] = 3;
            }
            break;
        }

        for (int j = i; j < n; j++) {
            const int b = nums[j];
            const int c = -(a + b);
            if (c >= SHIFT) continue;
            if (c < b) break;

            const int cc = get_c(c + SHIFT);

            if (!cc) continue;
            if (a==b && ca < 2) continue;
            else if (b==c && cc < 2) continue;

            temp[r][0] = a;
            temp[r][1] = b;
            temp[r][2] = c;
            res[r] = temp[r];
            size[r++] = 3;
        }
    }
    for (int i = 0; i < n; i++) {
        set_c(nums[i] + SHIFT, 0);
    }

    *returnSize = r;
    *returnColumnSizes = size;
    return res;
}