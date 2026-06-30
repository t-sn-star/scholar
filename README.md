# ScholarSync

ScholarSync is a Qt6/C++20 desktop scholarship tracker with a calendar-first workflow, SQLite persistence, onboarding, recommendations, document checklists, application progress, favorites, dark/light themes, and exports.

## Build

```powershell
cmake -S . -B build
cmake --build build --config Release
```

The app creates its SQLite database in the user's application data folder and seeds a starter scholarship catalog on first run.
