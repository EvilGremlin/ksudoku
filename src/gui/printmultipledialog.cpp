/***************************************************************************
 *   Copyright 2026 The KSudoku Developers                                 *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.         *
 ***************************************************************************/

#include "printmultipledialog.h"
#include "gamevariants.h"
#include "globals.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QIcon>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include <KGameDifficulty>
#include <KLocalizedString>

#include <utility>

PrintMultipleDialog::PrintMultipleDialog (QWidget * parent,
                                          ksudoku::GameVariantCollection * collection,
                                          ksudoku::GameVariant * initialVariant)
	: QDialog(parent),
	  m_collection(collection),
	  m_variantCombo(new QComboBox(this)),
	  m_difficultyCombo(new QComboBox(this)),
	  m_symmetryCombo(new QComboBox(this)),
	  m_countSpin(new QSpinBox(this)),
	  m_guessesSpin(new QSpinBox(this)),
	  m_triesSpin(new QSpinBox(this)),
	  m_perPageCombo(new QComboBox(this))
{
    setWindowTitle(i18nc("@title:window", "Generate and Print Multiple Puzzles"));

    auto * layout = new QVBoxLayout(this);
    auto * form   = new QFormLayout;

    for (ksudoku::GameVariant * variant : std::as_const(collection->m_variants)) {
        if (! variant->canPrint()) {
            continue;
        }
        const int row = m_variantCombo->count();
        const int collectionIndex = collection->m_variants.indexOf(variant);
        m_variantCombo->addItem(QIcon::fromTheme(variant->icon()),
                                variant->name(), collectionIndex);
        m_variantCombo->setItemData(row, variant->description(),
                                    Qt::ToolTipRole);
    }
    m_variantCombo->setToolTip(i18n("Choose the type of puzzle to generate."));
    form->addRow(i18n("Puzzle type:"), m_variantCombo);

    // Use the difficulty levels already registered by the main window so
    // that their order and titles match the difficulty selector there.
    const QList<const KGameDifficultyLevel *> levels =
        KGameDifficulty::global()->levels();
    for (const KGameDifficultyLevel * level : levels) {
        m_difficultyCombo->addItem(level->title(), m_difficultyCombo->count());
    }
    if (levels.isEmpty()) {
        m_difficultyCombo->addItem(i18nc("Difficulty level", "Very Easy"),
                                   VeryEasy);
        m_difficultyCombo->addItem(i18nc("Difficulty level", "Easy"), Easy);
        m_difficultyCombo->addItem(i18nc("Difficulty level", "Medium"), Medium);
        m_difficultyCombo->addItem(i18nc("Difficulty level", "Hard"), Hard);
        m_difficultyCombo->addItem(i18nc("Difficulty level", "Diabolical"),
                                   Diabolical);
        m_difficultyCombo->addItem(i18nc("Difficulty level", "Unlimited"),
                                   Unlimited);
    }
    m_difficultyCombo->setToolTip(
        i18n("Choose the difficulty of the generated puzzles."));
    form->addRow(i18n("Difficulty:"), m_difficultyCombo);

    m_symmetryCombo->addItem(i18nc("Symmetry of layout of clues", "Diagonal"),
                             DIAGONAL_1);
    m_symmetryCombo->addItem(i18nc("Symmetry of layout of clues", "Central"),
                             CENTRAL);
    m_symmetryCombo->addItem(i18nc("Symmetry of layout of clues", "Left-Right"),
                             LEFT_RIGHT);
    m_symmetryCombo->addItem(i18nc("Symmetry of layout of clues", "Spiral"),
                             SPIRAL);
    m_symmetryCombo->addItem(i18nc("Symmetry of layout of clues", "Four-Way"),
                             FOURWAY);
    m_symmetryCombo->addItem(i18nc("Symmetry of layout of clues", "Random Choice"),
                             RANDOM_SYM);
    m_symmetryCombo->addItem(i18n("No Symmetry"), NONE);
    m_symmetryCombo->setToolTip(i18nc(
        "Symmetry of layout of clues when puzzle starts",
        "Choose the symmetry of the clues in the generated puzzles."));
    form->addRow(i18n("Symmetry:"), m_symmetryCombo);

    m_countSpin->setRange(1, 200);
    m_countSpin->setValue(50);
    m_countSpin->setToolTip(
        i18n("Choose the maximum number of puzzles to print (1-200)."));
    form->addRow(i18n("Maximum puzzles to print:"), m_countSpin);

    m_guessesSpin->setRange(-1, 100);
    m_guessesSpin->setValue(0);
    m_guessesSpin->setSpecialValueText(i18n("Unlimited"));
    m_guessesSpin->setToolTip(i18n(
        "Maximum number of guesses allowed to solve each puzzle. "
        "Set to 0 to require puzzles solvable by logic alone, or "
        "Unlimited for no restriction."));
    form->addRow(i18n("Allowed guesses to solve:"), m_guessesSpin);

    m_triesSpin->setRange(1, 1000);
    m_triesSpin->setValue(20);
    m_triesSpin->setToolTip(i18n(
        "Number of attempts to generate an acceptable puzzle before moving "
        "on to the next puzzle."));
    form->addRow(i18n("Tries per puzzle:"), m_triesSpin);

    m_perPageCombo->addItem(i18n("1 puzzle per page"), 1);
    m_perPageCombo->addItem(i18n("2 puzzles per page"), 2);
    m_perPageCombo->addItem(i18n("4 puzzles per page"), 4);
    const int defaultPerPageIndex = m_perPageCombo->findData(2);
    if (defaultPerPageIndex >= 0) {
        m_perPageCombo->setCurrentIndex(defaultPerPageIndex);
    }
    form->addRow(i18n("Puzzles per page:"), m_perPageCombo);

    layout->addLayout(form);

    auto * buttons = new QDialogButtonBox(QDialogButtonBox::Ok |
                                          QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);

    if (initialVariant != nullptr) {
        const int initialVariantIndex =
            collection->m_variants.indexOf(initialVariant);
        const int initialVariantRow =
            m_variantCombo->findData(initialVariantIndex);
        if (initialVariantRow >= 0) {
            m_variantCombo->setCurrentIndex(initialVariantRow);
        }
    }
    const int difficultyIndex = m_difficultyCombo->findData(Hard);
    if (difficultyIndex >= 0) {
        m_difficultyCombo->setCurrentIndex(difficultyIndex);
    }
    else if (Hard < m_difficultyCombo->count()) {
        m_difficultyCombo->setCurrentIndex(Hard);
    }
    const int symmetryIndex = m_symmetryCombo->findData(RANDOM_SYM);
    if (symmetryIndex >= 0) {
        m_symmetryCombo->setCurrentIndex(symmetryIndex);
    }

    buttons->button(QDialogButtonBox::Ok)
        ->setEnabled(m_variantCombo->count() > 0);
}

bool PrintMultipleDialog::hasPrintableVariants() const
{
    return (m_variantCombo->count() > 0);
}

ksudoku::GameVariant * PrintMultipleDialog::selectedVariant() const
{
    if (! hasPrintableVariants()) {
        return nullptr;
    }
    const int variantIndex = m_variantCombo->currentData().toInt();
    if ((variantIndex < 0) ||
        (variantIndex >= m_collection->m_variants.count())) {
        return nullptr;
    }
    return m_collection->m_variants.at(variantIndex);
}

int PrintMultipleDialog::difficulty() const
{
    return m_difficultyCombo->currentData().toInt();
}

int PrintMultipleDialog::symmetry() const
{
    return m_symmetryCombo->currentData().toInt();
}

int PrintMultipleDialog::puzzleCount() const
{
    return m_countSpin->value();
}

int PrintMultipleDialog::puzzlesPerPage() const
{
    return m_perPageCombo->currentData().toInt();
}

int PrintMultipleDialog::triesPerPuzzle() const
{
    return m_triesSpin->value();
}

int PrintMultipleDialog::allowedGuesses() const
{
    return m_guessesSpin->value();
}
