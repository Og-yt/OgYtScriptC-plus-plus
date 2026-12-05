{-# LANGUAGE ForeignFunctionInterface #-}
{-# LANGUAGE Safe #-}

module Main where

import ArithmeticFFI (haskell_add_pure, haskell_subtract_pure, haskell_multiply_pure, haskell_divide_pure)
import SuggestionEngine
import Foreign.C
import System.Environment (getArgs)
import Control.Monad (when)

-- | Main program demonstrating Haskell arithmetic with suggestions
main :: IO ()
main = do
    args <- getArgs
    if null args
        then showMainMenu
        else executeCommand (head args) (tail args)

-- | Show main menu
showMainMenu :: IO ()
showMainMenu = do
    putStrLn ""
    putStrLn "╔════════════════════════════════════════════════════════════╗"
    putStrLn "║   Haskell Arithmetic with Suggestion Engine - Main Menu    ║"
    putStrLn "╚════════════════════════════════════════════════════════════╝"
    putStrLn ""
    putStrLn "USAGE: main.hs <command> [args]"
    putStrLn ""
    putStrLn "COMMANDS:"
    putStrLn ""
    putStrLn "  calc <operation> <a> <b>  - Perform calculation"
    putStrLn "                              Operations: add, sub, mul, div"
    putStrLn "                              Example: calc add 10.5 3.2"
    putStrLn ""
    putStrLn "  suggest <query>            - Get suggestions"
    putStrLn "                              Example: suggest add"
    putStrLn ""
    putStrLn "  search <term>              - Search suggestions"
    putStrLn "                              Example: search multiply"
    putStrLn ""
    putStrLn "  fuzzy <pattern>            - Fuzzy search"
    putStrLn "                              Example: fuzzy hmp"
    putStrLn ""
    putStrLn "  list                       - List all suggestions"
    putStrLn ""
    putStrLn "  demo                       - Run interactive demo"
    putStrLn ""
    putStrLn "EXAMPLES:"
    putStrLn ""
    putStrLn "  main.hs calc add 20.5 10.3"
    putStrLn "  main.hs suggest mul"
    putStrLn "  main.hs fuzzy hdp"
    putStrLn "  main.hs demo"
    putStrLn ""

-- | Execute command
executeCommand :: String -> [String] -> IO ()
executeCommand "calc" args
    | length args < 3 = putStrLn "Error: calc requires 3 arguments (operation, a, b)"
    | otherwise = performCalculation (head args) (args !! 1) (args !! 2)

executeCommand "suggest" args
    | null args = putStrLn "Error: suggest requires a query"
    | otherwise = do
        let query = unwords args
        putStrLn $ "\n📌 Suggestions for '" ++ query ++ "':"
        putStrLn ""
        suggestInteractive query

executeCommand "search" args
    | null args = putStrLn "Error: search requires a term"
    | otherwise = searchSuggestions (unwords args)

executeCommand "fuzzy" args
    | null args = putStrLn "Error: fuzzy requires a pattern"
    | otherwise = fuzzySearchSuggestions (unwords args)

executeCommand "list" _ = listAllSuggestions

executeCommand "demo" _ = runInteractiveDemo

executeCommand cmd _ = do
    putStrLn $ "Unknown command: " ++ cmd
    showMainMenu

-- | Perform arithmetic calculation with suggestion hints
performCalculation :: String -> String -> String -> IO ()
performCalculation opStr aStr bStr = do
    putStrLn ""
    putStrLn "╔════════════════════════════════════════════════════════════╗"
    putStrLn "║               Arithmetic Calculation Result                ║"
    putStrLn "╚════════════════════════════════════════════════════════════╝"
    putStrLn ""
    
    case (reads aStr :: [(Float, String)], reads bStr :: [(Float, String)]) of
        ([(a, "")], [(b, "")]) -> do
            let cA = realToFrac a :: CFloat
                cB = realToFrac b :: CFloat
            
            case opStr of
                "add" -> do
                    let result = haskell_add_pure cA cB
                    putStrLn $ "Operation: Addition"
                    putStrLn $ "Expression: " ++ show a ++ " + " ++ show b
                    putStrLn $ "Result: " ++ show (realToFrac result :: Float)
                    showOperationSuggestion "add"
                
                "sub" -> do
                    let result = haskell_subtract_pure cA cB
                    putStrLn $ "Operation: Subtraction"
                    putStrLn $ "Expression: " ++ show a ++ " - " ++ show b
                    putStrLn $ "Result: " ++ show (realToFrac result :: Float)
                    showOperationSuggestion "sub"
                
                "mul" -> do
                    let result = haskell_multiply_pure cA cB
                    putStrLn $ "Operation: Multiplication"
                    putStrLn $ "Expression: " ++ show a ++ " * " ++ show b
                    putStrLn $ "Result: " ++ show (realToFrac result :: Float)
                    showOperationSuggestion "mul"
                
                "div" -> do
                    let result = haskell_divide_pure cA cB
                    putStrLn $ "Operation: Division"
                    putStrLn $ "Expression: " ++ show a ++ " / " ++ show b
                    if b == 0
                        then putStrLn $ "Result: " ++ show (realToFrac result :: Float) ++ " (division by zero)"
                        else putStrLn $ "Result: " ++ show (realToFrac result :: Float)
                    showOperationSuggestion "div"
                
                _ -> putStrLn $ "Unknown operation: " ++ opStr
            
            putStrLn ""
        
        _ -> do
            putStrLn "Error: Could not parse arguments as numbers"
            putStrLn $ "Arguments: " ++ show [opStr, aStr, bStr]

-- | Show related function suggestions for an operation
showOperationSuggestion :: String -> IO ()
showOperationSuggestion op = do
    putStrLn ""
    putStrLn "💡 Related functions:"
    putStrLn ""
    let suggs = getSuggestions op
    if null suggs
        then putStrLn "  No suggestions found"
        else mapM_ putStrLn $ map (("  → " ++) . suggestionText) suggs

-- | Search suggestions
searchSuggestions :: String -> IO ()
searchSuggestions term = do
    putStrLn $ "\n🔍 Searching for '" ++ term ++ "':"
    putStrLn ""
    let results = getSuggestionsWithRanking term
    if null results
        then putStrLn "No suggestions found."
        else do
            putStrLn $ "Found " ++ show (length results) ++ " suggestion(s):"
            mapM_ putStrLn $ map (("  " ++) . formatSuggestion) results
    putStrLn ""

-- | Fuzzy search
fuzzySearchSuggestions :: String -> IO ()
fuzzySearchSuggestions pattern = do
    putStrLn $ "\n🔎 Fuzzy searching for '" ++ pattern ++ "':"
    putStrLn ""
    let results = fuzzyMatchSuggestions pattern
    if null results
        then putStrLn "No matching suggestions found."
        else do
            putStrLn $ "Found " ++ show (length results) ++ " match(es):"
            mapM_ putStrLn $ map (("  " ++) . formatSuggestion) results
    putStrLn ""

-- | Run interactive demo
runInteractiveDemo :: IO ()
runInteractiveDemo = do
    putStrLn ""
    putStrLn "╔════════════════════════════════════════════════════════════╗"
    putStrLn "║          Interactive Demonstration Mode - Demo             ║"
    putStrLn "╚════════════════════════════════════════════════════════════╝"
    putStrLn ""
    
    -- Demo 1: Basic calculation
    putStrLn "Demo 1: Basic Arithmetic"
    putStrLn "─────────────────────────"
    putStrLn "Calculating: 20.5 + 10.3"
    putStrLn ""
    performCalculation "add" "20.5" "10.3"
    
    -- Demo 2: Suggestions
    putStrLn "\nDemo 2: Getting Suggestions"
    putStrLn "──────────────────────────"
    suggestInteractive "mul"
    
    -- Demo 3: Search
    putStrLn "\nDemo 3: Searching Suggestions"
    putStrLn "──────────────────────────────"
    searchSuggestions "divide"
    
    -- Demo 4: Fuzzy search
    putStrLn "\nDemo 4: Fuzzy Search"
    putStrLn "────────────────────"
    fuzzySearchSuggestions "hsp"
    
    putStrLn "\n✓ Demo completed!"
    putStrLn ""
