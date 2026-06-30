#include "widgets/SetupWizard.h"

#include "database/DatabaseManager.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QVBoxLayout>
#include <QWizardPage>

SetupWizard::SetupWizard(QWidget *parent)
    : QWizard(parent)
{
    setWindowTitle("Welcome to ScholarSync");
    setWizardStyle(QWizard::ModernStyle);
    setOption(QWizard::NoBackButtonOnStartPage);
    setMinimumSize(720, 560);

    addPage(createIntroPage());
    addPage(createBirthPage());
    addPage(createGenderPage());
    addPage(createLocationPage());
    addPage(createEducationPage());
    addPage(createDegreePage());
    addPage(createDestinationPage());
    addPage(createCategoriesPage());

    connect(this, &QWizard::accepted, this, [this]() {
        DatabaseManager::instance().saveProfile(profile());
    });
}

QWizardPage *SetupWizard::createIntroPage()
{
    auto *page = new QWizardPage;
    page->setTitle("Let's personalize ScholarSync");
    page->setSubTitle("Your profile powers eligibility, recommendations, and reminders.");
    auto *layout = new QFormLayout(page);
    m_nickname = new QLineEdit;
    m_nickname->setPlaceholderText("Alex");
    layout->addRow("Nickname", m_nickname);
    return page;
}

QWizardPage *SetupWizard::createBirthPage()
{
    auto *page = new QWizardPage;
    page->setTitle("Age eligibility");
    page->setSubTitle("ScholarSync uses this only for scholarships with explicit age limits.");
    auto *layout = new QFormLayout(page);
    m_dateOfBirth = new QDateEdit(QDate::currentDate().addYears(-20));
    m_dateOfBirth->setCalendarPopup(true);
    m_dateOfBirth->setDisplayFormat("yyyy-MM-dd");
    m_dateOfBirth->setMinimumDate(QDate::currentDate().addYears(-90));
    m_dateOfBirth->setMaximumDate(QDate::currentDate().addYears(-12));
    layout->addRow("Date of birth", m_dateOfBirth);
    return page;
}

QWizardPage *SetupWizard::createGenderPage()
{
    auto *page = new QWizardPage;
    page->setTitle("Gender");
    page->setSubTitle("Used only where a scholarship explicitly requires it.");
    auto *layout = new QFormLayout(page);
    m_gender = new QComboBox;
    m_gender->addItems({"Male", "Female", "Other", "Prefer not to say"});
    layout->addRow("Gender", m_gender);
    return page;
}

QWizardPage *SetupWizard::createLocationPage()
{
    auto *page = new QWizardPage;
    page->setTitle("Location and institution");
    auto *layout = new QFormLayout(page);
    m_country = new QLineEdit;
    m_state = new QLineEdit;
    m_citizenship = new QLineEdit;
    m_nationality = new QLineEdit;
    m_university = new QLineEdit;
    layout->addRow("Country", m_country);
    layout->addRow("State / Province", m_state);
    layout->addRow("Citizenship", m_citizenship);
    layout->addRow("Nationality", m_nationality);
    layout->addRow("Current university", m_university);
    return page;
}

QWizardPage *SetupWizard::createEducationPage()
{
    auto *page = new QWizardPage;
    page->setTitle("Education level");
    auto *layout = new QFormLayout(page);
    m_level = new QComboBox;
    m_level->addItems({"High School", "Diploma", "Undergraduate", "Postgraduate", "Masters", "MPhil", "PhD", "Postdoctoral", "Research Fellow", "Working Professional", "Other"});
    layout->addRow("Current education level", m_level);
    return page;
}

QWizardPage *SetupWizard::createDegreePage()
{
    auto *page = new QWizardPage;
    page->setTitle("Degree interests");
    page->setSubTitle("Select all that apply. You can search by typing after focusing the list.");
    auto *layout = new QVBoxLayout(page);
    m_degrees = new QListWidget;
    m_degrees->setSelectionMode(QAbstractItemView::NoSelection);
    const QStringList degrees = {
        "Computer Science", "Artificial Intelligence", "Cyber Security", "Information Technology", "Software Engineering", "Electrical Engineering", "Mechanical Engineering", "Civil Engineering", "Chemical Engineering", "Biotechnology", "Data Science", "Medicine", "Dentistry", "Nursing", "Law", "Business Administration", "Economics", "Finance", "Commerce", "Psychology", "Mathematics", "Physics", "Chemistry", "Biology", "Architecture", "Agriculture", "Environmental Science", "Media Studies", "Education", "Arts", "History", "Political Science", "International Relations", "Statistics", "Animation", "Design", "Public Health", "Robotics", "Aerospace Engineering", "Pharmacy", "Veterinary Science", "Social Work", "Linguistics", "Philosophy", "Sociology", "Anthropology", "Geology", "Marine Science", "Hospitality", "Supply Chain", "Any"
    };
    for (const QString &degree : degrees) {
        auto *item = new QListWidgetItem(degree, m_degrees);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }
    layout->addWidget(m_degrees);
    return page;
}

QWizardPage *SetupWizard::createDestinationPage()
{
    auto *page = new QWizardPage;
    page->setTitle("Preferred study destination");
    auto *layout = new QFormLayout(page);
    m_destination = new QComboBox;
    m_destination->addItems({"India", "USA", "Canada", "UK", "Germany", "Australia", "Europe", "Japan", "Singapore", "Anywhere"});
    m_destination->setCurrentText("Anywhere");
    layout->addRow("Destination", m_destination);
    return page;
}

QWizardPage *SetupWizard::createCategoriesPage()
{
    auto *page = new QWizardPage;
    page->setTitle("Scholarship categories");
    auto *layout = new QVBoxLayout(page);
    m_categories = new QListWidget;
    m_categories->setSelectionMode(QAbstractItemView::NoSelection);
    const QStringList categories = {"Government", "Private", "NGO", "Research", "Women", "Minority", "Need Based", "Merit Based", "International", "Exchange Programs", "Fully Funded", "Partial", "Internships", "Research Grants"};
    for (const QString &category : categories) {
        auto *item = new QListWidgetItem(category, m_categories);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }
    layout->addWidget(m_categories);
    return page;
}

Profile SetupWizard::profile() const
{
    Profile profile;
    profile.nickname = m_nickname->text().trimmed().isEmpty() ? "Alex" : m_nickname->text().trimmed();
    profile.dateOfBirth = m_dateOfBirth->date();
    profile.gender = m_gender->currentText();
    profile.country = m_country->text().trimmed();
    profile.stateProvince = m_state->text().trimmed();
    profile.citizenship = m_citizenship->text().trimmed();
    profile.nationality = m_nationality->text().trimmed();
    profile.university = m_university->text().trimmed();
    profile.educationLevel = m_level->currentText();
    profile.degrees = checkedItems(m_degrees);
    if (profile.degrees.isEmpty()) {
        profile.degrees << profile.educationLevel;
    }
    profile.preferredDestination = m_destination->currentText();
    profile.categories = checkedItems(m_categories);
    return profile;
}

QStringList SetupWizard::checkedItems(QListWidget *list) const
{
    QStringList values;
    for (int i = 0; i < list->count(); ++i) {
        QListWidgetItem *item = list->item(i);
        if (item->checkState() == Qt::Checked) {
            values << item->text();
        }
    }
    return values;
}
