#include "Catalog.h"

LibraryItem* Catalog::byId(int id) {
    for (auto& it : m_impl.items())
        if (it.id == id)
            return &it;
    return nullptr;
}
