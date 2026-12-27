/*
 * TUGAS BESAR ANALISIS KOMPLEKSITAS ALGORITMA
 * Studi kasus: Identifikasi kelompok wilayah terdampak banjir pada grid
 *
 * Perbandingan:
 *   1. DFS Iteratif  : menggunakan stack eksplisit (std::vector sebagai stack).
 *   2. DFS Rekursif  : menggunakan pemanggilan fungsi rekursif.
 *
 * Lingkungan:
 *   Bahasa       : C++11 atau lebih baru
 *   IDE          : Code::Blocks
 *   Compiler     : GCC / MinGW
 *
 * Seed kelompok:
 *   103042500032 + 103042500050 = 206085000082
 *
 * Representasi grid:
 *   1 = sel terdampak banjir
 *   0 = sel tidak terdampak banjir
 *
 * Konektivitas menggunakan empat arah: atas, bawah, kiri, kanan.
 * Program ini merupakan simulasi data grid, bukan prediksi banjir nyata.
 */

#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <string>
#include <chrono>
#include <algorithm>
#include <limits>

using namespace std;

/* =========================================================
   1. KONFIGURASI EKSPERIMEN
   ========================================================= */

const uint64_t GROUP_SEED = UINT64_C(206085000082);
const int FLOOD_PERCENT = 40;
const int REPETITIONS = 5;

const vector<int> GRID_SIZES = {
    50, 75, 100, 150, 200,
    250, 300, 400, 450, 500
};

/* =========================================================
   2. STRUKTUR DATA HASIL
   ========================================================= */

struct RunResult {
    int componentCount;
    int floodedCellCount;
    uint64_t basicOperations;
    int maxRecursionDepth;
    double elapsedMilliseconds;

    RunResult()
        : componentCount(0),
          floodedCellCount(0),
          basicOperations(0),
          maxRecursionDepth(0),
          elapsedMilliseconds(0.0) {}
};

/* =========================================================
   3. GENERATOR PSEUDORANDOM SPLITMIX64
   =========================================================
   Generator ini menggunakan state 64-bit. Seed kelompok
   digunakan secara utuh dan hasilnya deterministik.
   ========================================================= */

class SplitMix64 {
private:
    uint64_t state;

public:
    explicit SplitMix64(uint64_t seed) : state(seed) {}

    uint64_t next() {
        uint64_t z = (state += UINT64_C(0x9E3779B97F4A7C15));
        z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
        z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);
        return z ^ (z >> 31);
    }

    int nextPercent() {
        return static_cast<int>(next() % 100);
    }
};

/* =========================================================
   4. PEMBANGKIT DATA GRID
   ========================================================= */

typedef vector<vector<int> > Grid;
typedef vector<vector<int> > LabelGrid;

Grid generateGrid(int rows, int cols, SplitMix64 &generator) {
    Grid grid(rows, vector<int>(cols, 0));

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            grid[r][c] =
                (generator.nextPercent() < FLOOD_PERCENT) ? 1 : 0;
        }
    }

    return grid;
}

/* =========================================================
   5. ARAH PERGERAKAN
   ========================================================= */

const int ROW_CHANGE[4] = {-1, 1, 0, 0};
const int COL_CHANGE[4] = {0, 0, -1, 1};

/* =========================================================
   6. DFS ITERATIF
   =========================================================
   Stack disimpan secara eksplisit menggunakan vector.
   Sel diberi label saat dimasukkan ke stack agar tidak
   dimasukkan lebih dari satu kali.

   Definisi operasi dasar yang dihitung:
   - 1 operasi untuk setiap sel grid yang diperiksa pada
     pemindaian awal.
   - 1 operasi untuk setiap sel banjir yang diproses.
   - 1 operasi untuk pemeriksaan setiap arah tetangga.

   Definisi yang sama dipakai pada DFS rekursif.
   ========================================================= */

void dfsIterativeComponent(
    const Grid &grid,
    LabelGrid &labels,
    int startRow,
    int startCol,
    int componentId,
    RunResult &result
) {
    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid[0].size());

    vector<pair<int, int> > stack;
    stack.push_back(make_pair(startRow, startCol));
    labels[startRow][startCol] = componentId;

    while (!stack.empty()) {
        pair<int, int> current = stack.back();
        stack.pop_back();

        int row = current.first;
        int col = current.second;

        ++result.basicOperations;
        ++result.floodedCellCount;

        for (int direction = 0; direction < 4; ++direction) {
            ++result.basicOperations;

            int nextRow = row + ROW_CHANGE[direction];
            int nextCol = col + COL_CHANGE[direction];

            if (nextRow >= 0 && nextRow < rows &&
                nextCol >= 0 && nextCol < cols) {

                if (grid[nextRow][nextCol] == 1 &&
                    labels[nextRow][nextCol] == 0) {

                    labels[nextRow][nextCol] = componentId;
                    stack.push_back(make_pair(nextRow, nextCol));
                }
            }
        }
    }
}

RunResult runDFSIterative(const Grid &grid, LabelGrid &labels) {
    RunResult result;

    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid[0].size());

    labels.assign(rows, vector<int>(cols, 0));

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            ++result.basicOperations;

            if (grid[r][c] == 1 && labels[r][c] == 0) {
                ++result.componentCount;

                dfsIterativeComponent(
                    grid, labels, r, c,
                    result.componentCount, result
                );
            }
        }
    }

    return result;
}

/* =========================================================
   7. DFS REKURSIF
   =========================================================
   Fungsi memanggil dirinya sendiri untuk setiap tetangga
   yang memenuhi syarat. Parameter depth mencatat jumlah
   pemanggilan DFS aktif pada jalur rekursi saat itu.
   ========================================================= */

void dfsRecursiveComponent(
    const Grid &grid,
    LabelGrid &labels,
    int row,
    int col,
    int componentId,
    int depth,
    RunResult &result
) {
    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid[0].size());

    labels[row][col] = componentId;

    ++result.basicOperations;
    ++result.floodedCellCount;

    if (depth > result.maxRecursionDepth) {
        result.maxRecursionDepth = depth;
    }

    for (int direction = 0; direction < 4; ++direction) {
        ++result.basicOperations;

        int nextRow = row + ROW_CHANGE[direction];
        int nextCol = col + COL_CHANGE[direction];

        if (nextRow >= 0 && nextRow < rows &&
            nextCol >= 0 && nextCol < cols) {

            if (grid[nextRow][nextCol] == 1 &&
                labels[nextRow][nextCol] == 0) {

                dfsRecursiveComponent(
                    grid, labels,
                    nextRow, nextCol,
                    componentId, depth + 1, result
                );
            }
        }
    }
}

RunResult runDFSRecursive(const Grid &grid, LabelGrid &labels) {
    RunResult result;

    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid[0].size());

    labels.assign(rows, vector<int>(cols, 0));

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            ++result.basicOperations;

            if (grid[r][c] == 1 && labels[r][c] == 0) {
                ++result.componentCount;

                dfsRecursiveComponent(
                    grid, labels, r, c,
                    result.componentCount, 1, result
                );
            }
        }
    }

    return result;
}

/* =========================================================
   8. VALIDASI KEBENARAN
   =========================================================
   Membandingkan:
   - jumlah komponen;
   - jumlah sel banjir;
   - label setiap sel pada kedua hasil.
   ========================================================= */

bool validateResults(
    const LabelGrid &iterativeLabels,
    const LabelGrid &recursiveLabels,
    const RunResult &iterativeResult,
    const RunResult &recursiveResult
) {
    if (iterativeResult.componentCount !=
        recursiveResult.componentCount) {
        return false;
    }

    if (iterativeResult.floodedCellCount !=
        recursiveResult.floodedCellCount) {
        return false;
    }

    if (iterativeLabels.size() != recursiveLabels.size()) {
        return false;
    }

    for (size_t r = 0; r < iterativeLabels.size(); ++r) {
        if (iterativeLabels[r] != recursiveLabels[r]) {
            return false;
        }
    }

    return true;
}

/* =========================================================
   9. PENGUJIAN KASUS TEPI
   ========================================================= */

bool runEdgeCase(
    const string &caseName,
    const Grid &grid,
    int expectedComponents,
    int expectedFloodedCells
) {
    LabelGrid iterativeLabels;
    LabelGrid recursiveLabels;

    RunResult iterativeResult = runDFSIterative(grid, iterativeLabels);
    RunResult recursiveResult = runDFSRecursive(grid, recursiveLabels);

    bool valid = validateResults(
        iterativeLabels, recursiveLabels,
        iterativeResult, recursiveResult
    );

    if (iterativeResult.componentCount != expectedComponents ||
        iterativeResult.floodedCellCount != expectedFloodedCells) {
        valid = false;
    }

    cout << "[" << (valid ? "LULUS" : "GAGAL") << "] "
         << caseName << endl;

    return valid;
}

bool runAllEdgeTests() {
    bool allPassed = true;

    cout << "\n========== PENGUJIAN KASUS TEPI ==========\n";

    allPassed = runEdgeCase(
        "Grid seluruhnya 0",
        Grid{{0, 0}, {0, 0}}, 0, 0
    ) && allPassed;

    allPassed = runEdgeCase(
        "Grid seluruhnya 1",
        Grid{{1, 1}, {1, 1}}, 1, 4
    ) && allPassed;

    allPassed = runEdgeCase(
        "Grid satu sel",
        Grid{{1}}, 1, 1
    ) && allPassed;

    allPassed = runEdgeCase(
        "Dua sel diagonal tidak terhubung",
        Grid{{1, 0}, {0, 1}}, 2, 2
    ) && allPassed;

    allPassed = runEdgeCase(
        "Komponen pada batas grid",
        Grid{{1, 1, 0}, {0, 1, 0}}, 1, 3
    ) && allPassed;

    return allPassed;
}

/* =========================================================
   10. PENGUKURAN WAKTU
   =========================================================
   Menggunakan high_resolution_clock dari <chrono>.
   Label hasil dialokasikan sebelum timer dimulai. Waktu
   mencakup pemindaian dan proses DFS, tetapi tidak mencakup
   pembangkitan grid dan alokasi label.
   ========================================================= */

double measureIterative(
    const Grid &grid,
    LabelGrid &labels,
    RunResult &result
) {
    typedef chrono::high_resolution_clock Clock;

    Clock::time_point start = Clock::now();
    result = runDFSIterative(grid, labels);
    Clock::time_point finish = Clock::now();

    return chrono::duration<double, milli>(finish - start).count();
}

double measureRecursive(
    const Grid &grid,
    LabelGrid &labels,
    RunResult &result
) {
    typedef chrono::high_resolution_clock Clock;

    Clock::time_point start = Clock::now();
    result = runDFSRecursive(grid, labels);
    Clock::time_point finish = Clock::now();

    return chrono::duration<double, milli>(finish - start).count();
}

/* =========================================================
   11. MENULIS HEADER CSV
   ========================================================= */

void writeCSVHeader(ofstream &file) {
    file
        << "Baris,Kolom,Repetisi,Algoritma,"
        << "Jumlah_Komponen,Jumlah_Sel_Banjir,"
        << "Operasi_Dasar,Kedalaman_Rekursi,"
        << "Waktu_Milidetik,Validasi\n";
}

/* =========================================================
   12. EKSPERIMEN UTAMA
   ========================================================= */

bool runExperiments() {
    ofstream csvFile("hasil_dfs_cpp.csv");
    ofstream summaryFile("ringkasan_dfs_cpp.csv");

    if (!csvFile.is_open() || !summaryFile.is_open()) {
        cerr << "ERROR: Tidak dapat membuat hasil_dfs_cpp.csv.\n";
        cerr << "Periksa izin folder tempat program dijalankan.\n";
        return false;
    }

    writeCSVHeader(csvFile);
    csvFile << fixed << setprecision(6);

    summaryFile
        << "Ukuran_Baris,Ukuran_Kolom,Algoritma,"
        << "Rata_Rata_Waktu_ms,Median_Waktu_ms,"
        << "Rata_Rata_Operasi,Kedalaman_Maksimum_Rekursi\n";
    summaryFile << fixed << setprecision(6);

    cout << "\n========== INFORMASI EKSPERIMEN ==========\n";
    cout << "Seed kelompok       : " << GROUP_SEED << endl;
    cout << "Peluang sel banjir  : " << FLOOD_PERCENT << "%" << endl;
    cout << "Jumlah ukuran       : " << GRID_SIZES.size() << endl;
    cout << "Pengulangan/ukuran  : " << REPETITIONS << endl;
    cout << "Jumlah baris data   : "
         << GRID_SIZES.size() * REPETITIONS * 2 << endl;

    SplitMix64 generator(GROUP_SEED);
    bool allValid = true;

    for (size_t sizeIndex = 0;
         sizeIndex < GRID_SIZES.size();
         ++sizeIndex) {

        int rows = GRID_SIZES[sizeIndex];
        int cols = GRID_SIZES[sizeIndex];

        cout << "\n========== GRID " << rows << " x "
             << cols << " ==========\n";

        vector<double> iterativeTimes;
        vector<double> recursiveTimes;
        vector<uint64_t> iterativeOperations;
        vector<uint64_t> recursiveOperations;
        int maximumRecursiveDepth = 0;

        for (int repetition = 1;
             repetition <= REPETITIONS;
             ++repetition) {

            Grid grid = generateGrid(rows, cols, generator);

            LabelGrid iterativeLabels;
            LabelGrid recursiveLabels;

            RunResult iterativeResult;
            RunResult recursiveResult;

            /*
             * Urutan eksekusi dibuat bergantian untuk mengurangi
             * bias akibat salah satu algoritma selalu dijalankan
             * lebih dahulu.
             */
            if (repetition % 2 == 1) {
                iterativeResult.elapsedMilliseconds =
                    measureIterative(grid, iterativeLabels, iterativeResult);

                recursiveResult.elapsedMilliseconds =
                    measureRecursive(grid, recursiveLabels, recursiveResult);
            } else {
                recursiveResult.elapsedMilliseconds =
                    measureRecursive(grid, recursiveLabels, recursiveResult);

                iterativeResult.elapsedMilliseconds =
                    measureIterative(grid, iterativeLabels, iterativeResult);
            }

            bool valid = validateResults(
                iterativeLabels, recursiveLabels,
                iterativeResult, recursiveResult
            );

            if (!valid) {
                allValid = false;
            }

            iterativeTimes.push_back(iterativeResult.elapsedMilliseconds);
            recursiveTimes.push_back(recursiveResult.elapsedMilliseconds);
            iterativeOperations.push_back(iterativeResult.basicOperations);
            recursiveOperations.push_back(recursiveResult.basicOperations);

            if (recursiveResult.maxRecursionDepth > maximumRecursiveDepth) {
                maximumRecursiveDepth = recursiveResult.maxRecursionDepth;
            }

            cout << "Pengulangan " << repetition
                 << " | Iteratif: "
                 << iterativeResult.elapsedMilliseconds << " ms"
                 << " | Rekursif: "
                 << recursiveResult.elapsedMilliseconds << " ms"
                 << " | Validasi: " << (valid ? "LULUS" : "GAGAL")
                 << endl;

            csvFile
                << rows << ","
                << cols << ","
                << repetition << ","
                << "Iteratif" << ","
                << iterativeResult.componentCount << ","
                << iterativeResult.floodedCellCount << ","
                << iterativeResult.basicOperations << ","
                << 0 << ","
                << iterativeResult.elapsedMilliseconds << ","
                << (valid ? 1 : 0) << "\n";

            csvFile
                << rows << ","
                << cols << ","
                << repetition << ","
                << "Rekursif" << ","
                << recursiveResult.componentCount << ","
                << recursiveResult.floodedCellCount << ","
                << recursiveResult.basicOperations << ","
                << recursiveResult.maxRecursionDepth << ","
                << recursiveResult.elapsedMilliseconds << ","
                << (valid ? 1 : 0) << "\n";
        }

        /*
         * Ringkasan statistik per ukuran:
         * rata-rata dan median waktu dihitung dari lima pengulangan.
         */
        sort(iterativeTimes.begin(), iterativeTimes.end());
        sort(recursiveTimes.begin(), recursiveTimes.end());

        double iterativeMean = 0.0;
        double recursiveMean = 0.0;
        double iterativeOperationMean = 0.0;
        double recursiveOperationMean = 0.0;

        for (int i = 0; i < REPETITIONS; ++i) {
            iterativeMean += iterativeTimes[i];
            recursiveMean += recursiveTimes[i];
            iterativeOperationMean +=
                static_cast<double>(iterativeOperations[i]);
            recursiveOperationMean +=
                static_cast<double>(recursiveOperations[i]);
        }

        iterativeMean /= REPETITIONS;
        recursiveMean /= REPETITIONS;
        iterativeOperationMean /= REPETITIONS;
        recursiveOperationMean /= REPETITIONS;

        double iterativeMedian = iterativeTimes[REPETITIONS / 2];
        double recursiveMedian = recursiveTimes[REPETITIONS / 2];

        summaryFile
            << rows << "," << cols << ",Iteratif,"
            << iterativeMean << "," << iterativeMedian << ","
            << iterativeOperationMean << ",0\n";

        summaryFile
            << rows << "," << cols << ",Rekursif,"
            << recursiveMean << "," << recursiveMedian << ","
            << recursiveOperationMean << ","
            << maximumRecursiveDepth << "\n";

        cout << "Rata-rata waktu | Iteratif: " << iterativeMean
             << " ms | Rekursif: " << recursiveMean << " ms\n";
    }

    csvFile.close();
    summaryFile.close();

    cout << "\n========== RINGKASAN EKSPERIMEN ==========\n";
    cout << "Validasi seluruh pengujian: "
         << (allValid ? "SEMUA LULUS" : "ADA YANG GAGAL")
         << endl;
    cout << "Data mentah tersimpan pada : hasil_dfs_cpp.csv\n";
    cout << "Statistik tersimpan pada   : ringkasan_dfs_cpp.csv\n";

    return allValid;
}

/* =========================================================
   13. MAIN
   ========================================================= */

int main() {
    cout << "====================================================\n";
    cout << " PERBANDINGAN DFS ITERATIF DAN DFS REKURSIF\n";
    cout << " IDENTIFIKASI WILAYAH TERDAMPAK BANJIR PADA GRID\n";
    cout << "====================================================\n";

    if (!runAllEdgeTests()) {
        cout << "\nPengujian kasus tepi gagal.\n";
        cout << "Eksperimen utama tidak dijalankan.\n";
        return 1;
    }

    cout << "\nSemua pengujian kasus tepi lulus.\n";

    if (!runExperiments()) {
        cout << "\nEksperimen gagal diselesaikan.\n";
        return 1;
    }

    cout << "\nProgram selesai.\n";
    cout << "Silakan buka file hasil_dfs_cpp.csv untuk analisis.\n";

    return 0;
}
