#!/usr/bin/env runhaskell

{-# LANGUAGE Safe #-}

import SuggestionEngine
import System.Environment (getArgs)
import Control.Monad (unless)

-- | Main program demonstrating the suggestion engine
main :: IO ()
main = do
    args <- getArgs
    if null args
        then showHelp
        else handleCommand (head args) (tail args)

-- | Handle commands
handleCommand :: String -> [String] -> IO ()
handleCommand "suggest" args
    | null args = do
        putStrLn "Usage: runhaskell suggestion_test.hs suggest <query>"
        putStrLn "Example: runhaskell suggestion_test.hs suggest add"
    | otherwise = suggestInteractive (unwords args)

handleCommand "list" _ = listAllSuggestions

handleCommand "demo" _ = runDemo

handleCommand "search" args
    | null args = putStrLn "Usage: runhaskell suggestion_test.hs search <term>"
    | otherwise = searchSuggestions (unwords args)

handleCommand "fuzzy" args
    | null args = putStrLn "Usage: runhaskell suggestion_test.hs fuzzy <pattern>"
    | otherwise = fuzzySearchSuggestions (unwords args)

handleCommand "type" args
    | null args = putStrLn "Usage: runhaskell suggestion_test.hs type <type_name>"
    | otherwise = searchByType (unwords args)

handleCommand cmd _ = do
    putStrLn $ "Unknown command: " ++ cmd
    showHelp

-- | Show help
showHelp :: IO ()
showHelp = do
    putStrLn ""
    putStrLn "╔════════════════════════════════════════════════════════╗"
    putStrLn "║   Haskell Arithmetic Suggestion Engine - Interactive   ║"
    putStrLn "╚════════════════════════════════════════════════════════╝"
    putStrLn ""
    putStrLn "USAGE:"
    putStrLn ""
    putStrLn "  runhaskell suggestion_test.hs <command> [args]"
    putStrLn ""
    putStrLn "COMMANDS:"
    putStrLn ""
    putStrLn "  suggest <query>   - Get suggestions for a query"
    putStrLn "                      Example: suggest add"
    putStrLn ""
    putStrLn "  list              - List all available suggestions"
    putStrLn ""
    putStrLn "  search <term>     - Search suggestions by term"
    putStrLn "                      Example: search multiply"
    putStrLn ""
    putStrLn "  fuzzy <pattern>   - Fuzzy search suggestions"
    putStrLn "                      Example: fuzzy hsp (matches haskell_subtract_pure)"
    putStrLn ""
    putStrLn "  type <type_name>  - Find suggestions by type"
    putStrLn "                      Example: type FunctionSuggestion"
    putStrLn ""
    putStrLn "  demo              - Run interactive demo"
    putStrLn ""
    putStrLn "EXAMPLES:"
    putStrLn ""
    putStrLn "  runhaskell suggestion_test.hs suggest add"
    putStrLn "  runhaskell suggestion_test.hs list"
    putStrLn "  runhaskell suggestion_test.hs fuzzy hdp"
    putStrLn "  runhaskell suggestion_test.hs demo"
    putStrLn ""

-- | Search suggestions by term
searchSuggestions :: String -> IO ()
searchSuggestions term = do
    putStrLn $ "\nSearching for suggestions containing '" ++ term ++ "':"
    putStrLn ""
    let results = getSuggestionsWithRanking term
    if null results
        then putStrLn "No suggestions found."
        else do
            putStrLn $ "Found " ++ show (length results) ++ " suggestion(s):"
            mapM_ putStrLn $ map (("  " ++) . formatSuggestion) results
    putStrLn ""

-- | Fuzzy search suggestions
fuzzySearchSuggestions :: String -> IO ()
fuzzySearchSuggestions pattern = do
    putStrLn $ "\nFuzzy searching for pattern '" ++ pattern ++ "':"
    putStrLn ""
    let results = fuzzyMatchSuggestions pattern
    if null results
        then putStrLn "No matching suggestions found."
        else do
            putStrLn $ "Found " ++ show (length results) ++ " match(es):"
            mapM_ putStrLn $ map (("  " ++) . formatSuggestion) results
    putStrLn ""

-- | Search suggestions by type
searchByType :: String -> IO ()
searchByType typeName = do
    putStrLn $ "\nSearching for suggestions of type '" ++ typeName ++ "':"
    putStrLn ""
    case typeName of
        "FunctionSuggestion" -> do
            let results = getAllFunctionSuggestions
            mapM_ putStrLn $ map (("  " ++) . formatSuggestion) results
        "OperationSuggestion" -> do
            let results = getAllOperationSuggestions
            mapM_ putStrLn $ map (("  " ++) . formatSuggestion) results
        "TypeSuggestion" -> do
            let results = getAllTypeSuggestions
            mapM_ putStrLn $ map (("  " ++) . formatSuggestion) results
        _ -> do
            putStrLn "Unknown type. Available types:"
            putStrLn "  - FunctionSuggestion"
            putStrLn "  - OperationSuggestion"
            putStrLn "  - TypeSuggestion"
            putStrLn "  - ParameterSuggestion"
    putStrLn ""

-- | Run interactive demo
runDemo :: IO ()
runDemo = do
    putStrLn ""
    putStrLn "╔════════════════════════════════════════════════════════╗"
    putStrLn "║          Interactive Suggestion Engine Demo             ║"
    putStrLn "╚════════════════════════════════════════════════════════╝"
    putStrLn ""
    
    putStrLn "Demo 1: Searching for 'add'"
    putStrLn "─────────────────────────────"
    suggestInteractive "add"
    
    putStrLn "\nDemo 2: Searching for 'mul'"
    putStrLn "─────────────────────────────"
    suggestInteractive "mul"
    
    putStrLn "\nDemo 3: Searching for 'float'"
    putStrLn "──────────────────────────────"
    suggestInteractive "float"
    
    putStrLn "\nDemo 4: Fuzzy search for 'hmp' (should match haskell_multiply_pure)"
    putStrLn "───────────────────────────────────────────────────────────────────"
    putStrLn "Fuzzy matching results:"
    let fuzzyResults = fuzzyMatchSuggestions "hmp"
    if null fuzzyResults
        then putStrLn "  No fuzzy matches found"
        else mapM_ putStrLn $ map (("  " ++) . formatSuggestion) fuzzyResults
    
    putStrLn "\nDemo 5: Get all function suggestions"
    putStrLn "──────────────────────────────────────"
    putStrLn "Available functions:"
    mapM_ putStrLn $ map (("  " ++) . suggestionText) getAllFunctionSuggestions
    
    putStrLn "\nDemo 6: Get specific suggestion"
    putStrLn "───────────────────────────────"
    case getSuggestionByName "haskell_add_pure" of
        Just s -> putStrLn $ "Found: " ++ formatSuggestion s
        Nothing -> putStrLn "Suggestion not found"
    
    putStrLn ""
    putStrLn "✓ Demo completed!"
    putStrLn ""
