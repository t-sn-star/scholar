#pragma once

#include "models/Profile.h"

#include <QWizard>

class QComboBox;
class QDateEdit;
class QLineEdit;
class QListWidget;

class SetupWizard : public QWizard
{
    Q_OBJECT

public:
    explicit SetupWizard(QWidget *parent = nullptr);
    Profile profile() const;

private:
    QLineEdit *m_nickname = nullptr;
    QDateEdit *m_dateOfBirth = nullptr;
    QComboBox *m_gender = nullptr;
    QLineEdit *m_country = nullptr;
    QLineEdit *m_state = nullptr;
    QLineEdit *m_citizenship = nullptr;
    QLineEdit *m_nationality = nullptr;
    QLineEdit *m_university = nullptr;
    QComboBox *m_level = nullptr;
    QListWidget *m_degrees = nullptr;
    QComboBox *m_destination = nullptr;
    QListWidget *m_categories = nullptr;

    QWizardPage *createIntroPage();
    QWizardPage *createBirthPage();
    QWizardPage *createGenderPage();
    QWizardPage *createLocationPage();
    QWizardPage *createEducationPage();
    QWizardPage *createDegreePage();
    QWizardPage *createDestinationPage();
    QWizardPage *createCategoriesPage();
    QStringList checkedItems(QListWidget *list) const;
};
