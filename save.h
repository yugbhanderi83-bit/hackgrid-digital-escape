#pragma once
#include <emscripten.h>

// Save the player's progress in the browser's local storage
inline void saveProgress(int room, int score, int lives) {
    EM_ASM({
        localStorage.setItem('hackgrid_room', $0);
        localStorage.setItem('hackgrid_score', $1);
        localStorage.setItem('hackgrid_lives', $2);
    }, room, score, lives);
}

inline int loadRoom() {
    return EM_ASM_INT({
        var v = localStorage.getItem('hackgrid_room');
        return v === null ? 0 : parseInt(v);
    });
}

inline int loadScore() {
    return EM_ASM_INT({
        var v = localStorage.getItem('hackgrid_score');
        return v === null ? 0 : parseInt(v);
    });
}

inline int loadLives() {
    return EM_ASM_INT({
        var v = localStorage.getItem('hackgrid_lives');
        return v === null ? 3 : parseInt(v);
    });
}

inline void clearProgress() {
    EM_ASM({
        localStorage.removeItem('hackgrid_room');
        localStorage.removeItem('hackgrid_score');
        localStorage.removeItem('hackgrid_lives');
    });
}
