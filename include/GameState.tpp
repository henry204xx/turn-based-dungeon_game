#include "GameState.hpp"

template<typename T>
vector<T> GameState::flattenMatrix(const vector<vector<T>>& matrix) {
    vector<T> result;
    for (const auto& row : matrix) {
        result.insert(result.end(), row.begin(), row.end());
    }
    return result;
}

template<typename T>
vector<std::vector<T>> GameState::reshapeToMatrix(const vector<T>& flat, int maxRows, int maxCols) {
    vector<std::vector<T>> result;
    int total = flat.size();
    int index = 0;

    for (int r = 0; r < maxRows && index < total; ++r) {
        vector<T> row;
        for (int c = 0; c < maxCols && index < total; ++c) {
            row.push_back(flat[index++]);
        }
        result.push_back(row);
    }

    return result;
}