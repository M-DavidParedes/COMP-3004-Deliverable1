#ifndef CATALOG_H
#define CATALOG_H
#include "IStorage.h"

class Catalog {
public:
    explicit Catalog(IStorage& impl) : m_impl(impl) {}
    const QVector<LibraryItem>& all() const { return m_impl.items(); }
    LibraryItem* byId(int id);

private:
    IStorage& m_impl;
};

#endif // CATALOG_H
