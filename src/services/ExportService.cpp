#include "services/ExportService.h"

#include <QFile>
#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPrinter>
#include <QTextDocument>
#include <QTextStream>

namespace {
QString csvEscape(QString value)
{
    value.replace('"', "\"\"");
    return '"' + value + '"';
}

QJsonObject scholarshipJson(const Scholarship &item)
{
    QJsonObject object;
    object["name"] = item.name;
    object["country"] = item.country;
    object["organization"] = item.organization;
    object["officialWebsite"] = item.officialWebsite;
    object["openingDate"] = item.openingDate.toString(Qt::ISODate);
    object["closingDate"] = item.closingDate.toString(Qt::ISODate);
    object["resultDate"] = item.resultDate.toString(Qt::ISODate);
    object["amount"] = item.amount;
    object["currency"] = item.currency;
    object["eligibility"] = item.eligibility;
    object["progressStatus"] = item.progressStatus;
    object["bookmarked"] = item.bookmarked;
    object["tags"] = QJsonArray::fromStringList(item.tags);
    object["documents"] = QJsonArray::fromStringList(item.requiredDocuments);
    return object;
}
}

ExportService::ExportService(QObject *parent)
    : QObject(parent)
{
}

bool ExportService::exportCsv(const QString &path, const QList<Scholarship> &scholarships) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream out(&file);
    out << "Name,Country,Organization,Opening Date,Closing Date,Result Date,Amount,Currency,Status,Tags\n";
    for (const Scholarship &item : scholarships) {
        out << csvEscape(item.name) << ',' << csvEscape(item.country) << ',' << csvEscape(item.organization) << ','
            << csvEscape(item.openingDate.toString(Qt::ISODate)) << ',' << csvEscape(item.closingDate.toString(Qt::ISODate)) << ','
            << csvEscape(item.resultDate.toString(Qt::ISODate)) << ',' << item.amount << ',' << csvEscape(item.currency) << ','
            << csvEscape(item.progressStatus) << ',' << csvEscape(item.tags.join("; ")) << '\n';
    }
    return true;
}

bool ExportService::exportJson(const QString &path, const QList<Scholarship> &scholarships, const Profile &profile) const
{
    QJsonObject root;
    root["application"] = "ScholarSync";
    root["exportedAt"] = QDateTime::currentDateTimeUtc().toString(Qt::ISODate);
    QJsonObject profileJson;
    profileJson["nickname"] = profile.nickname;
    profileJson["country"] = profile.country;
    profileJson["educationLevel"] = profile.educationLevel;
    profileJson["degrees"] = QJsonArray::fromStringList(profile.degrees);
    profileJson["preferredDestination"] = profile.preferredDestination;
    root["profile"] = profileJson;

    QJsonArray array;
    for (const Scholarship &item : scholarships) {
        array.append(scholarshipJson(item));
    }
    root["scholarships"] = array;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    return true;
}

bool ExportService::exportExcelXml(const QString &path, const QList<Scholarship> &scholarships) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QTextStream out(&file);
    out << "<?xml version=\"1.0\"?>\n"
        << "<?mso-application progid=\"Excel.Sheet\"?>\n"
        << "<Workbook xmlns=\"urn:schemas-microsoft-com:office:spreadsheet\" xmlns:ss=\"urn:schemas-microsoft-com:office:spreadsheet\">\n"
        << "<Worksheet ss:Name=\"Scholarships\"><Table>\n";
    out << "<Row><Cell><Data ss:Type=\"String\">Name</Data></Cell><Cell><Data ss:Type=\"String\">Country</Data></Cell><Cell><Data ss:Type=\"String\">Organization</Data></Cell><Cell><Data ss:Type=\"String\">Deadline</Data></Cell><Cell><Data ss:Type=\"String\">Amount</Data></Cell><Cell><Data ss:Type=\"String\">Status</Data></Cell></Row>\n";
    for (const Scholarship &item : scholarships) {
        out << "<Row>"
            << "<Cell><Data ss:Type=\"String\">" << item.name.toHtmlEscaped() << "</Data></Cell>"
            << "<Cell><Data ss:Type=\"String\">" << item.country.toHtmlEscaped() << "</Data></Cell>"
            << "<Cell><Data ss:Type=\"String\">" << item.organization.toHtmlEscaped() << "</Data></Cell>"
            << "<Cell><Data ss:Type=\"String\">" << item.closingDate.toString(Qt::ISODate) << "</Data></Cell>"
            << "<Cell><Data ss:Type=\"Number\">" << item.amount << "</Data></Cell>"
            << "<Cell><Data ss:Type=\"String\">" << item.progressStatus.toHtmlEscaped() << "</Data></Cell>"
            << "</Row>\n";
    }
    out << "</Table></Worksheet></Workbook>\n";
    return true;
}

bool ExportService::exportPdf(const QString &path, const QList<Scholarship> &scholarships, const Profile &profile) const
{
    QString html;
    html += "<h1>ScholarSync Export</h1>";
    html += "<p>Profile: " + profile.nickname.toHtmlEscaped() + " | " + profile.educationLevel.toHtmlEscaped() + "</p>";
    html += "<table border='1' cellspacing='0' cellpadding='6' width='100%'>";
    html += "<tr><th>Name</th><th>Country</th><th>Organization</th><th>Deadline</th><th>Amount</th><th>Status</th></tr>";
    for (const Scholarship &item : scholarships) {
        html += "<tr><td>" + item.name.toHtmlEscaped() + "</td><td>" + item.country.toHtmlEscaped() + "</td><td>" + item.organization.toHtmlEscaped() + "</td><td>" + item.closingDate.toString(Qt::ISODate) + "</td><td>" + QString::number(item.amount, 'f', 0) + " " + item.currency.toHtmlEscaped() + "</td><td>" + item.progressStatus.toHtmlEscaped() + "</td></tr>";
    }
    html += "</table>";

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(path);
    QTextDocument document;
    document.setHtml(html);
    document.print(&printer);
    return QFile::exists(path);
}
