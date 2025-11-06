#ifndef LIBRARY_H
#define LIBRARY_H

#include "Models.h"
#include <QObject>
#include <QStandardItemModel>

class Library : public QObject {
    Q_OBJECT
public:
    explicit Library(QObject* parent = nullptr);

    // Data reset & defaults
    void loadDefaults(); // 20 items + 7 users

    // Lookup users
    std::shared_ptr<User> findUserByName(const QString& name) const;

    // Expose models for UI
    QStandardItemModel* catalogueModel();  // All items
    QStandardItemModel* loansModel(const QString& patronName);    // loans for patron
    QStandardItemModel* holdsModel(const QString& patronName);    // holds for patron

    // Patron actions
    bool borrowItem(const QString& patronName, int itemId, QString& error);
    bool returnItem(const QString& patronName, int itemId, QString& error);
    bool placeHold(const QString& patronName, int itemId, QString& error);
    bool cancelHold(const QString& patronName, int itemId, QString& error);

    // Helpers
    std::shared_ptr<Item> getItem(int itemId);
    std::shared_ptr<Patron> getPatron(const QString& patronName);

signals:
    void dataChanged();

private:
    // Storage
    std::vector<std::shared_ptr<Item>> items_;
    std::vector<std::shared_ptr<User>> users_;

    // UI models
    QStandardItemModel catModel_;

    // Rebuilders
    void rebuildCatalogueModel();
    void rebuildLoansModel(const QString& patronName, QStandardItemModel* into);
    void rebuildHoldsModel(const QString& patronName, QStandardItemModel* into);

    // Constants
    static constexpr int MAX_ACTIVE_LOANS = 3;
    static constexpr int LOAN_DAYS = 14;
};

#endif // LIBRARY_H
