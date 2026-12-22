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

#ifndef _PRINTMULTIPLEDIALOG_H_
#define _PRINTMULTIPLEDIALOG_H_

#include <QDialog>

class QComboBox;
class QSpinBox;

namespace ksudoku {
class GameVariant;
class GameVariantCollection;
}

/**
 * Dialog for choosing the puzzle type, generation parameters, number of
 * puzzles and page layout when generating multiple puzzles to print.
 */
class PrintMultipleDialog : public QDialog
{
public:
    PrintMultipleDialog (QWidget * parent,
                         ksudoku::GameVariantCollection * collection,
                         ksudoku::GameVariant * initialVariant);

    bool hasPrintableVariants() const;
    ksudoku::GameVariant * selectedVariant() const;
    int difficulty() const;
    int symmetry() const;
    int puzzleCount() const;
    int puzzlesPerPage() const;
    int triesPerPuzzle() const;

    /**
     * Allowed number of guesses needed to solve each puzzle:
     * -1 means unlimited, 0 means logic alone (no guessing).
     */
    int allowedGuesses() const;

private:
    ksudoku::GameVariantCollection * m_collection;
    QComboBox * m_variantCombo;
    QComboBox * m_difficultyCombo;
    QComboBox * m_symmetryCombo;
    QSpinBox  * m_countSpin;
    QSpinBox  * m_guessesSpin;
    QSpinBox  * m_triesSpin;
    QComboBox * m_perPageCombo;
};

#endif // _PRINTMULTIPLEDIALOG_H_
