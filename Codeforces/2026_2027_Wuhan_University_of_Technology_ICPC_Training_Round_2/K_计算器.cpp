#include <bits/stdc++.h>
using namespace std;

template <typename S, S (*Multiply)(S, S), S (*Add)(S, S), S (*Zero)(),
          S (*One)(), bool (*IsZero)(S)>
class Matrix {
   public:
    Matrix(size_t rows, size_t cols) : rows_(rows), cols_(cols) {
        data_.assign(rows_, vector<S>(cols_, Zero()));
    }

    Matrix(const vector<vector<S>>& init) {
        if (init.empty()) {
            rows_ = cols_ = 0;
            return;
        }
        rows_ = init.size();
        cols_ = init[0].size();
        data_ = init;
        for (const auto& row : data_) {
            assert(row.size() == cols_);
        }
    }

    size_t rows() const { return rows_; }

    size_t cols() const { return cols_; }

    S& operator()(size_t i, size_t j) {
        assert(i < rows_ && j < cols_);
        return data_[i][j];
    }

    const S& operator()(size_t i, size_t j) const {
        assert(i < rows_ && j < cols_);
        return data_[i][j];
    }

    Matrix operator*(const Matrix& other) const {
        assert(cols_ == other.rows_);
        Matrix result(rows_, other.cols_);
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t k = 0; k < cols_; ++k) {
                S aik = data_[i][k];
                if (IsZero(aik)) {
                    continue;
                }
                for (size_t j = 0; j < other.cols_; ++j) {
                    result(i, j) =
                        Add(result(i, j), Multiply(aik, other(k, j)));
                }
            }
        }
        return result;
    }

    Matrix pow(long long exponent) const {
        assert(rows_ == cols_);
        assert(exponent >= 0);
        Matrix result = Identity(rows_);
        Matrix base = *this;
        while (exponent > 0) {
            if (exponent & 1) {
                result = result * base;
            }
            base = base * base;
            exponent >>= 1;
        }
        return result;
    }

    static Matrix Identity(size_t n) {
        Matrix I(n, n);
        for (size_t i = 0; i < n; ++i) {
            I(i, i) = One();
        }
        return I;
    }

    void Print() const {
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < cols_; ++j) {
                cout << data_[i][j] << " \n"[j == cols_ - 1];
            }
        }
    }

   private:
    size_t rows_;
    size_t cols_;
    vector<vector<S>> data_;
};

long long z;

long long Multiply(long long s1, long long s2) { return s1 * s2 % z; }

long long Add(long long s1, long long s2) { return (s1 + s2) % z; }

long long Zero() { return 0; }

long long One() { return 1; }

bool IsZero(long long s) { return s == 0; }

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long x, y;
        cin >> x >> y >> z;
        vector<vector<long long>> nums = {{10, 1}, {0, 1}};
        Matrix<long long, Multiply, Add, Zero, One, IsZero> matrix(nums);
        matrix = matrix.pow(x);
        cout << matrix(0, 1) * y % z << '\n';
    }

    return 0;
}