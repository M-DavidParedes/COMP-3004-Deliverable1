# HinLIBS D1 – Part 2 Vertical Prototype (Qt Widgets, C++17, Qt6)

## Build & Run (Qt Creator on Ubuntu VM)
1. Open `CMakeLists.txt` in Qt Creator.
2. Configure with Qt 6.x (Desktop).
3. Build and Run.

## Default Patron Names (case-insensitive)
- "Patron One", "Patron Two", "Patron Three", "Patron Four", "Patron Five"

## Other Users (routes but read-only placeholders)
- Librarian: "Libby"
- Admin: "Root"

## Features (Patron)
- Browse Catalogue (all items, availability shown)
- Borrow (max 3 active loans, due in 14 days, honors FIFO holds)
- Return (frees item and removes from loans)
- Place Hold (only on checked-out items, queue position shown)
- Cancel Hold
- View Account: active loans (title, due date, days remaining), active holds (title, queue position)

## Reset On Exit
- All data reloaded to defaults on returning to startup.
