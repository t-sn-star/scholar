#include "database/DatabaseManager.h"

#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QVariant>

namespace {
QString joinList(const QStringList &items)
{
    return items.join("\n");
}

QStringList splitList(const QString &value)
{
    return value.split('\n', Qt::SkipEmptyParts);
}

QDate offsetDate(int days)
{
    return QDate::currentDate().addDays(days);
}
}

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager manager;
    return manager;
}

bool DatabaseManager::initialize()
{
    const QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(appData);
    m_databasePath = appData + "/scholarsync.sqlite";

    if (!QSqlDatabase::contains(m_connectionName)) {
        QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
        database.setDatabaseName(m_databasePath);
    }

    if (!db().open()) {
        return false;
    }

    QSqlQuery pragma(db());
    pragma.exec("PRAGMA foreign_keys = ON");

    return createSchema() && seedIfNeeded();
}

QSqlDatabase DatabaseManager::db() const
{
    return QSqlDatabase::database(m_connectionName);
}

QString DatabaseManager::databasePath() const
{
    return m_databasePath;
}

bool DatabaseManager::createSchema()
{
    const QStringList statements = {
        "CREATE TABLE IF NOT EXISTS profiles ("
        "id INTEGER PRIMARY KEY CHECK (id = 1), nickname TEXT NOT NULL, date_of_birth TEXT, gender TEXT, "
        "country TEXT, state_province TEXT, citizenship TEXT, nationality TEXT, university TEXT, "
        "education_level TEXT, degrees TEXT, preferred_destination TEXT, categories TEXT)",

        "CREATE TABLE IF NOT EXISTS scholarships ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT NOT NULL, country TEXT, organization TEXT, "
        "official_website TEXT, opening_date TEXT, closing_date TEXT, result_date TEXT, amount REAL, "
        "currency TEXT, eligibility TEXT, min_age INTEGER, max_age INTEGER, gender_requirement TEXT, "
        "degree_requirement TEXT, cgpa_requirement REAL, description TEXT, logo TEXT, application_link TEXT, status TEXT)",

        "CREATE TABLE IF NOT EXISTS scholarship_tags ("
        "scholarship_id INTEGER NOT NULL, tag TEXT NOT NULL, "
        "FOREIGN KEY(scholarship_id) REFERENCES scholarships(id) ON DELETE CASCADE)",

        "CREATE TABLE IF NOT EXISTS scholarship_documents ("
        "scholarship_id INTEGER NOT NULL, document TEXT NOT NULL, "
        "FOREIGN KEY(scholarship_id) REFERENCES scholarships(id) ON DELETE CASCADE)",

        "CREATE TABLE IF NOT EXISTS application_progress ("
        "scholarship_id INTEGER PRIMARY KEY, status TEXT NOT NULL DEFAULT 'Interested', updated_at TEXT, "
        "FOREIGN KEY(scholarship_id) REFERENCES scholarships(id) ON DELETE CASCADE)",

        "CREATE TABLE IF NOT EXISTS checklist_items ("
        "scholarship_id INTEGER NOT NULL, document TEXT NOT NULL, completed INTEGER NOT NULL DEFAULT 0, "
        "PRIMARY KEY(scholarship_id, document), "
        "FOREIGN KEY(scholarship_id) REFERENCES scholarships(id) ON DELETE CASCADE)",

        "CREATE TABLE IF NOT EXISTS favorite_folders ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT UNIQUE NOT NULL)",

        "CREATE TABLE IF NOT EXISTS favorites ("
        "scholarship_id INTEGER PRIMARY KEY, folder_id INTEGER, "
        "FOREIGN KEY(scholarship_id) REFERENCES scholarships(id) ON DELETE CASCADE, "
        "FOREIGN KEY(folder_id) REFERENCES favorite_folders(id) ON DELETE SET NULL)"
    };

    for (const QString &statement : statements) {
        QSqlQuery query(db());
        if (!query.exec(statement)) {
            return false;
        }
    }
    return true;
}

bool DatabaseManager::seedIfNeeded()
{
    QSqlQuery count(db());
    if (!count.exec("SELECT COUNT(*) FROM scholarships") || !count.next()) {
        return false;
    }
    if (count.value(0).toInt() > 0) {
        return true;
    }

    struct Seed {
        QString name;
        QString country;
        QString org;
        QString site;
        int openOffset;
        int closeOffset;
        int resultOffset;
        double amount;
        QString currency;
        QString eligibility;
        int minAge;
        int maxAge;
        QString gender;
        QString degrees;
        double cgpa;
        QStringList docs;
        QString description;
        QStringList tags;
    };

    const QList<Seed> seeds = {
        {"Global Future Leaders Scholarship", "USA", "Horizon Education Trust", "https://example.org/future-leaders", -20, 5, 72, 25000, "USD", "Merit based international applicants with leadership evidence.", 17, 30, "Any", "Computer Science\nData Science\nBusiness Administration\nEconomics\nInternational Relations", 3.2, {"Transcript", "Resume", "Essay", "Recommendation Letter", "Passport"}, "A competitive award for emerging leaders pursuing undergraduate or masters study.", {"International", "Merit Based", "Fully Funded"}},
        {"DAAD Research Mobility Grant", "Germany", "DAAD", "https://www.daad.de", 8, 64, 122, 12000, "EUR", "Research applicants with a strong academic proposal.", 20, 40, "Any", "Masters\nMPhil\nPhD\nPostdoctoral\nResearch Fellow", 3.0, {"Research Proposal", "CV", "Transcript", "Language Test"}, "Research mobility funding for graduate students and early career researchers.", {"Research", "Germany", "International"}},
        {"Commonwealth Shared Scholarship", "UK", "Commonwealth Scholarship Commission", "https://cscuk.fcdo.gov.uk", -42, 16, 96, 18000, "GBP", "Applicants from eligible Commonwealth countries with development impact.", 18, 45, "Any", "Masters\nPublic Health\nEducation\nEngineering\nEnvironmental Science", 3.0, {"Passport", "Transcript", "Statement of Purpose", "Recommendation Letter"}, "A fully funded masters scholarship supporting development-focused study.", {"Fully Funded", "Government", "Need Based"}},
        {"Women in Technology Fellowship", "Canada", "Northstar Foundation", "https://example.org/wit", -9, 28, 80, 15000, "CAD", "Women and non-binary applicants in computing or engineering.", 18, 35, "Female", "Computer Science\nArtificial Intelligence\nCyber Security\nSoftware Engineering\nElectrical Engineering", 3.1, {"Resume", "Essay", "Transcript", "Identity Card"}, "Funding and mentorship for women entering high-growth technology fields.", {"Women", "Private", "Merit Based"}},
        {"India National Merit Scholarship", "India", "Ministry of Education", "https://www.education.gov.in", -80, -1, 44, 100000, "INR", "Indian students with strong academic records.", 16, 28, "Any", "High School\nDiploma\nUndergraduate\nCommerce\nScience\nArts", 3.0, {"Income Certificate", "Transcript", "Identity Card", "Photo"}, "National award supporting high-achieving students across disciplines.", {"Government", "Merit Based", "India"}},
        {"Australia Destination Award", "Australia", "Study Australia", "https://www.studyaustralia.gov.au", 18, 90, 150, 22000, "AUD", "International students applying to regional Australian universities.", 18, 38, "Any", "Undergraduate\nMasters\nAgriculture\nNursing\nEnvironmental Science\nEngineering", 2.8, {"Passport", "Transcript", "Statement of Purpose", "Language Test"}, "Tuition support for students choosing regional campus destinations.", {"International", "Partial", "Australia"}},
        {"Singapore Innovation Scholarship", "Singapore", "Innovation Singapore", "https://example.sg/innovation", -15, 35, 101, 30000, "SGD", "Applicants in innovation, technology, design, or entrepreneurship.", 18, 32, "Any", "Artificial Intelligence\nDesign\nData Science\nBusiness Administration\nSoftware Engineering", 3.3, {"Resume", "Portfolio", "Essay", "Transcript"}, "A high-value award for students building technology-enabled products.", {"Private", "Merit Based", "International"}},
        {"Japan MEXT Pathways Award", "Japan", "MEXT", "https://www.studyinjapan.go.jp", 40, 135, 210, 160000, "JPY", "International applicants nominated for Japanese university study.", 17, 35, "Any", "Undergraduate\nMasters\nPhD\nEngineering\nMedicine\nInternational Relations", 3.0, {"Passport", "Transcript", "Language Test", "Recommendation Letter"}, "Government-backed funding for study and research in Japan.", {"Government", "Fully Funded", "Japan"}},
        {"Climate Research Grant", "Europe", "European Research Network", "https://example.eu/climate", -3, 21, 70, 9000, "EUR", "Research proposals on climate, agriculture, or environmental science.", 21, 50, "Any", "Environmental Science\nAgriculture\nBiology\nChemistry\nPhD\nResearch Fellow", 3.0, {"Research Proposal", "CV", "Transcript"}, "Project funding for climate resilience research.", {"Research", "Research Grants", "Europe"}},
        {"First Generation Need Grant", "Canada", "Open Access Scholars", "https://example.ca/need", 5, 45, 100, 8000, "CAD", "Need based support for first generation students.", 16, 30, "Any", "Undergraduate\nDiploma\nNursing\nEducation\nCommerce\nPsychology", 2.5, {"Income Certificate", "Transcript", "Essay", "Identity Card"}, "Need based award designed to reduce access barriers.", {"Need Based", "NGO", "Partial"}},
        {"Exchange Semester Mobility Fund", "Europe", "Global Campus Alliance", "https://example.org/exchange", -30, 12, 66, 5000, "EUR", "Students nominated by their current university for exchange.", 18, 29, "Any", "Undergraduate\nMasters\nAny", 2.7, {"Transcript", "Passport", "University Nomination", "Language Test"}, "Short-term mobility funding for one exchange semester.", {"Exchange Programs", "International", "Partial"}},
        {"Biomedical Scholars Award", "USA", "Life Sciences Foundation", "https://example.org/biomed", 24, 88, 160, 20000, "USD", "Applicants in medicine, dentistry, nursing, biology, or biotechnology.", 18, 34, "Any", "Medicine\nDentistry\nNursing\nBiotechnology\nBiology", 3.4, {"Transcript", "Resume", "Essay", "Recommendation Letter"}, "Scholarship for students pursuing health and life-science careers.", {"Private", "Merit Based", "Research"}}
    };

    QSqlDatabase database = db();
    database.transaction();

    QSqlQuery insert(database);
    insert.prepare("INSERT INTO scholarships (name, country, organization, official_website, opening_date, closing_date, result_date, amount, currency, eligibility, min_age, max_age, gender_requirement, degree_requirement, cgpa_requirement, description, logo, application_link, status) "
                   "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");

    for (const Seed &seed : seeds) {
        insert.addBindValue(seed.name);
        insert.addBindValue(seed.country);
        insert.addBindValue(seed.org);
        insert.addBindValue(seed.site);
        insert.addBindValue(offsetDate(seed.openOffset).toString(Qt::ISODate));
        insert.addBindValue(offsetDate(seed.closeOffset).toString(Qt::ISODate));
        insert.addBindValue(offsetDate(seed.resultOffset).toString(Qt::ISODate));
        insert.addBindValue(seed.amount);
        insert.addBindValue(seed.currency);
        insert.addBindValue(seed.eligibility);
        insert.addBindValue(seed.minAge);
        insert.addBindValue(seed.maxAge);
        insert.addBindValue(seed.gender);
        insert.addBindValue(seed.degrees);
        insert.addBindValue(seed.cgpa);
        insert.addBindValue(seed.description);
        insert.addBindValue(seed.name.left(1).toUpper());
        insert.addBindValue(seed.site);
        insert.addBindValue("Applications Open");
        if (!insert.exec()) {
            database.rollback();
            return false;
        }

        const int id = insert.lastInsertId().toInt();
        QSqlQuery tag(database);
        tag.prepare("INSERT INTO scholarship_tags (scholarship_id, tag) VALUES (?, ?)");
        for (const QString &value : seed.tags) {
            tag.addBindValue(id);
            tag.addBindValue(value);
            if (!tag.exec()) {
                database.rollback();
                return false;
            }
        }

        QSqlQuery doc(database);
        doc.prepare("INSERT INTO scholarship_documents (scholarship_id, document) VALUES (?, ?)");
        QSqlQuery check(database);
        check.prepare("INSERT INTO checklist_items (scholarship_id, document, completed) VALUES (?, ?, 0)");
        for (const QString &value : seed.docs) {
            doc.addBindValue(id);
            doc.addBindValue(value);
            check.addBindValue(id);
            check.addBindValue(value);
            if (!doc.exec() || !check.exec()) {
                database.rollback();
                return false;
            }
        }

        QSqlQuery progress(database);
        progress.prepare("INSERT INTO application_progress (scholarship_id, status, updated_at) VALUES (?, 'Interested', datetime('now'))");
        progress.addBindValue(id);
        if (!progress.exec()) {
            database.rollback();
            return false;
        }
    }

    QSqlQuery folders(database);
    folders.exec("INSERT OR IGNORE INTO favorite_folders (name) VALUES ('Dream Scholarships')");
    folders.exec("INSERT OR IGNORE INTO favorite_folders (name) VALUES ('Germany')");
    folders.exec("INSERT OR IGNORE INTO favorite_folders (name) VALUES ('2026')");
    folders.exec("INSERT OR IGNORE INTO favorite_folders (name) VALUES ('Research')");
    folders.exec("INSERT OR IGNORE INTO favorite_folders (name) VALUES ('Masters')");

    return database.commit();
}

bool DatabaseManager::profileExists() const
{
    QSqlQuery query(db());
    return query.exec("SELECT 1 FROM profiles WHERE id = 1") && query.next();
}

Profile DatabaseManager::loadProfile() const
{
    Profile profile;
    QSqlQuery query(db());
    if (query.exec("SELECT id, nickname, date_of_birth, gender, country, state_province, citizenship, nationality, university, education_level, degrees, preferred_destination, categories FROM profiles WHERE id = 1") && query.next()) {
        profile.id = query.value(0).toInt();
        profile.nickname = query.value(1).toString();
        profile.dateOfBirth = QDate::fromString(query.value(2).toString(), Qt::ISODate);
        profile.gender = query.value(3).toString();
        profile.country = query.value(4).toString();
        profile.stateProvince = query.value(5).toString();
        profile.citizenship = query.value(6).toString();
        profile.nationality = query.value(7).toString();
        profile.university = query.value(8).toString();
        profile.educationLevel = query.value(9).toString();
        profile.degrees = splitList(query.value(10).toString());
        profile.preferredDestination = query.value(11).toString();
        profile.categories = splitList(query.value(12).toString());
    }
    return profile;
}

bool DatabaseManager::saveProfile(const Profile &profile)
{
    QSqlQuery query(db());
    query.prepare("INSERT INTO profiles (id, nickname, date_of_birth, gender, country, state_province, citizenship, nationality, university, education_level, degrees, preferred_destination, categories) "
                  "VALUES (1, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?) "
                  "ON CONFLICT(id) DO UPDATE SET nickname=excluded.nickname, date_of_birth=excluded.date_of_birth, gender=excluded.gender, country=excluded.country, state_province=excluded.state_province, citizenship=excluded.citizenship, nationality=excluded.nationality, university=excluded.university, education_level=excluded.education_level, degrees=excluded.degrees, preferred_destination=excluded.preferred_destination, categories=excluded.categories");
    query.addBindValue(profile.nickname);
    query.addBindValue(profile.dateOfBirth.toString(Qt::ISODate));
    query.addBindValue(profile.gender);
    query.addBindValue(profile.country);
    query.addBindValue(profile.stateProvince);
    query.addBindValue(profile.citizenship);
    query.addBindValue(profile.nationality);
    query.addBindValue(profile.university);
    query.addBindValue(profile.educationLevel);
    query.addBindValue(joinList(profile.degrees));
    query.addBindValue(profile.preferredDestination);
    query.addBindValue(joinList(profile.categories));
    return query.exec();
}

QList<Scholarship> DatabaseManager::scholarships() const
{
    QList<Scholarship> results;
    QSqlQuery query(db());
    query.exec("SELECT s.id, s.name, s.country, s.organization, s.official_website, s.opening_date, s.closing_date, s.result_date, s.amount, s.currency, s.eligibility, s.min_age, s.max_age, s.gender_requirement, s.degree_requirement, s.cgpa_requirement, s.description, s.logo, s.application_link, s.status, COALESCE(p.status, 'Interested'), f.scholarship_id IS NOT NULL, COALESCE(ff.name, '') "
               "FROM scholarships s "
               "LEFT JOIN application_progress p ON p.scholarship_id = s.id "
               "LEFT JOIN favorites f ON f.scholarship_id = s.id "
               "LEFT JOIN favorite_folders ff ON ff.id = f.folder_id "
               "ORDER BY s.closing_date ASC");
    while (query.next()) {
        results.append(scholarshipFromQuery(query));
    }
    return results;
}

QList<Scholarship> DatabaseManager::scholarshipsForDate(const QDate &date) const
{
    QList<Scholarship> matches;
    for (const Scholarship &scholarship : scholarships()) {
        if (scholarship.openingDate == date || scholarship.closingDate == date || scholarship.resultDate == date) {
            matches.append(scholarship);
        }
    }
    return matches;
}

Scholarship DatabaseManager::scholarshipById(int id) const
{
    for (const Scholarship &scholarship : scholarships()) {
        if (scholarship.id == id) {
            return scholarship;
        }
    }
    return {};
}

Scholarship DatabaseManager::scholarshipFromQuery(const QSqlQuery &query) const
{
    Scholarship item;
    item.id = query.value(0).toInt();
    item.name = query.value(1).toString();
    item.country = query.value(2).toString();
    item.organization = query.value(3).toString();
    item.officialWebsite = query.value(4).toString();
    item.openingDate = QDate::fromString(query.value(5).toString(), Qt::ISODate);
    item.closingDate = QDate::fromString(query.value(6).toString(), Qt::ISODate);
    item.resultDate = QDate::fromString(query.value(7).toString(), Qt::ISODate);
    item.amount = query.value(8).toDouble();
    item.currency = query.value(9).toString();
    item.eligibility = query.value(10).toString();
    item.minAge = query.value(11).toInt();
    item.maxAge = query.value(12).toInt();
    item.genderRequirement = query.value(13).toString();
    item.degreeRequirements = splitList(query.value(14).toString());
    item.cgpaRequirement = query.value(15).toDouble();
    item.description = query.value(16).toString();
    item.logo = query.value(17).toString();
    item.applicationLink = query.value(18).toString();
    item.status = query.value(19).toString();
    item.progressStatus = query.value(20).toString();
    item.bookmarked = query.value(21).toBool();
    item.bookmarkFolder = query.value(22).toString();
    item.tags = listForScholarship(item.id, "scholarship_tags", "tag");
    item.requiredDocuments = listForScholarship(item.id, "scholarship_documents", "document");
    return item;
}

QStringList DatabaseManager::listForScholarship(int scholarshipId, const QString &table, const QString &column) const
{
    QStringList values;
    QSqlQuery query(db());
    query.prepare(QString("SELECT %1 FROM %2 WHERE scholarship_id = ? ORDER BY %1").arg(column, table));
    query.addBindValue(scholarshipId);
    if (query.exec()) {
        while (query.next()) {
            values.append(query.value(0).toString());
        }
    }
    return values;
}

bool DatabaseManager::updateProgress(int scholarshipId, const QString &status)
{
    QSqlQuery query(db());
    query.prepare("INSERT INTO application_progress (scholarship_id, status, updated_at) VALUES (?, ?, datetime('now')) "
                  "ON CONFLICT(scholarship_id) DO UPDATE SET status=excluded.status, updated_at=excluded.updated_at");
    query.addBindValue(scholarshipId);
    query.addBindValue(status);
    return query.exec();
}

bool DatabaseManager::setBookmarked(int scholarshipId, bool bookmarked, const QString &folder)
{
    if (!bookmarked) {
        QSqlQuery remove(db());
        remove.prepare("DELETE FROM favorites WHERE scholarship_id = ?");
        remove.addBindValue(scholarshipId);
        return remove.exec();
    }

    QSqlQuery folderQuery(db());
    folderQuery.prepare("INSERT OR IGNORE INTO favorite_folders (name) VALUES (?)");
    folderQuery.addBindValue(folder.isEmpty() ? "Dream Scholarships" : folder);
    if (!folderQuery.exec()) {
        return false;
    }

    QSqlQuery idQuery(db());
    idQuery.prepare("SELECT id FROM favorite_folders WHERE name = ?");
    idQuery.addBindValue(folder.isEmpty() ? "Dream Scholarships" : folder);
    if (!idQuery.exec() || !idQuery.next()) {
        return false;
    }

    QSqlQuery favorite(db());
    favorite.prepare("INSERT INTO favorites (scholarship_id, folder_id) VALUES (?, ?) "
                     "ON CONFLICT(scholarship_id) DO UPDATE SET folder_id=excluded.folder_id");
    favorite.addBindValue(scholarshipId);
    favorite.addBindValue(idQuery.value(0));
    return favorite.exec();
}

bool DatabaseManager::setChecklistItem(int scholarshipId, const QString &document, bool completed)
{
    QSqlQuery query(db());
    query.prepare("INSERT INTO checklist_items (scholarship_id, document, completed) VALUES (?, ?, ?) "
                  "ON CONFLICT(scholarship_id, document) DO UPDATE SET completed=excluded.completed");
    query.addBindValue(scholarshipId);
    query.addBindValue(document);
    query.addBindValue(completed ? 1 : 0);
    return query.exec();
}

QMap<QString, bool> DatabaseManager::checklistFor(int scholarshipId) const
{
    QMap<QString, bool> items;
    QSqlQuery query(db());
    query.prepare("SELECT document, completed FROM checklist_items WHERE scholarship_id = ? ORDER BY document");
    query.addBindValue(scholarshipId);
    if (query.exec()) {
        while (query.next()) {
            items.insert(query.value(0).toString(), query.value(1).toBool());
        }
    }
    return items;
}

QStringList DatabaseManager::favoriteFolders() const
{
    QStringList folders;
    QSqlQuery query(db());
    if (query.exec("SELECT name FROM favorite_folders ORDER BY name")) {
        while (query.next()) {
            folders.append(query.value(0).toString());
        }
    }
    return folders;
}
